#include <Arduino.h>
#include <DNSServer.h>
#include <LiquidCrystal_I2C.h>
#include <LittleFS.h>
#include <WebServer.h>
#include <WiFi.h>
#include <Wire.h>

#include "config.h"
#include "venue_data.h"

namespace {

WebServer server(HTTP_PORT);
DNSServer dnsServer;
LiquidCrystal_I2C lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

struct ButtonState {
  uint8_t pin;
  bool lastReading;
  bool stableState;
  bool longHandled;
  unsigned long lastChangeMs;
  unsigned long pressedAtMs;
};

ButtonState btn1 = {BTN_1_PIN, HIGH, HIGH, false, 0, 0};
ButtonState btn2 = {BTN_2_PIN, HIGH, HIGH, false, 0, 0};
bool comboHandled = false;

constexpr uint8_t LCD_PAGE_COUNT = 5;
uint8_t lcdPage = 0;
uint8_t activeSceneIndex = (DEFAULT_SCENE_INDEX < DEMO_SCENE_COUNT) ? DEFAULT_SCENE_INDEX : 0;
bool menuMode = false;
uint8_t menuCursor = 0;

enum KarizmaMode : uint8_t {
  KARIZMA_ON = 0,     // 10 sn sonra 17-Byte animasyonu
  KARIZMA_OFF = 1,    // 10 sn sonra ekrani kapat
  KARIZMA_FOCUS = 2,  // Hareketsizlikte ekran acik ve sabit kalsin
};

constexpr uint8_t KARIZMA_MODE_COUNT = 3;
KarizmaMode karizmaMode = KARIZMA_ON;
bool idleScreenActive = false;
bool lcdSleeping = false;
unsigned long lastActivityMs = 0;
unsigned long lastIdleStepMs = 0;
int idleTextCol = 0;
int idleTextDir = 1;

const char *karizmaModeLabel(KarizmaMode mode) {
  switch (mode) {
    case KARIZMA_ON:
      return "ACIK";
    case KARIZMA_OFF:
      return "KAPALI";
    case KARIZMA_FOCUS:
      return "FOCUS";
    default:
      return "ACIK";
  }
}

unsigned long lastLcdUpdateMs = 0;
bool lcdDirty = true;
char lastLcdLine0[LCD_COLS + 1] = "";
char lastLcdLine1[LCD_COLS + 1] = "";

unsigned long tempMsgUntilMs = 0;
bool tempMsgActive = false;
char tempMsgLine0[LCD_COLS + 1] = "";
char tempMsgLine1[LCD_COLS + 1] = "";

constexpr const char *JSON_CT = "application/json; charset=utf-8";
constexpr const char *HTML_CT = "text/html; charset=utf-8";
constexpr const char *VENUE_TMP_PATH = "/venue.tmp";
constexpr const char *KARIZMA_FILE_PATH = "/karizma.txt";

bool littleFsReady = false;
bool editMode = false;
unsigned long editModeEnteredAt = 0;
uint32_t currentDataVersion = 1;

// Tüm cevaplara eklenen ortak başlıklar.
void addCommonHeaders() {
  server.sendHeader("Cache-Control", "no-store, max-age=0");
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type, X-Edit-Code, Accept-Language");
  server.sendHeader("X-Schema-Version", String(SCHEMA_VERSION));
}

// Frontend'den gelen dil bilgisini okur (?lang=en veya Accept-Language: en).
bool isEnglishRequest() {
  if (server.hasArg("lang")) {
    String lang = server.arg("lang");
    lang.trim();
    lang.toLowerCase();
    if (lang.startsWith("en")) return true;
    if (lang.startsWith("tr")) return false;
  }
  if (server.hasHeader("Accept-Language")) {
    String hdr = server.header("Accept-Language");
    hdr.trim();
    hdr.toLowerCase();
    if (hdr.startsWith("en")) return true;
  }
  return false;
}

// Flash'tan (PROGMEM) doğrudan gönderir; gövde RAM'e kopyalanmaz.
void sendJson_P(int code, PGM_P body) {
  addCommonHeaders();
  server.send_P(code, JSON_CT, body);
}

void sendJson(int code, const String &body) {
  addCommonHeaders();
  server.send(code, JSON_CT, body);
}

void sendJsonError(int code, const char *err, const char *msg) {
  char body[256];
  snprintf(body, sizeof(body), "{\"error\":\"%s\",\"message\":\"%s\"}", err, msg);
  sendJson(code, body);
}

void sendHtml_P(int code, PGM_P body) {
  addCommonHeaders();
  server.send_P(code, HTML_CT, body);
}

// Harici kütüphane olmadan JSON gövdesinden basit string alan değeri okur.
String extractJsonStringValue(const String &body, const char *key) {
  const String pattern = String("\"") + key + "\"";
  const int keyPos = body.indexOf(pattern);
  if (keyPos < 0) return "";

  int pos = body.indexOf(':', keyPos + pattern.length());
  if (pos < 0) return "";
  pos++;

  while (pos < static_cast<int>(body.length()) && isspace(static_cast<unsigned char>(body[pos]))) {
    pos++;
  }
  if (pos >= static_cast<int>(body.length()) || body[pos] != '"') return "";
  pos++;

  const int endQuote = body.indexOf('"', pos);
  if (endQuote < 0) return "";
  return body.substring(pos, endQuote);
}

// JSON içinden sayısal dataVersion alanını okumaya çalışır; bulamazsa 0 döner.
uint32_t parseDataVersion(const String &json) {
  const int keyPos = json.indexOf("\"dataVersion\"");
  if (keyPos < 0) return 0;

  int pos = json.indexOf(':', keyPos + 13);
  if (pos < 0) return 0;
  pos++;

  while (pos < static_cast<int>(json.length()) && isspace(static_cast<unsigned char>(json[pos]))) {
    pos++;
  }
  if (pos >= static_cast<int>(json.length()) || !isdigit(static_cast<unsigned char>(json[pos]))) {
    return 0;
  }

  return static_cast<uint32_t>(strtoul(json.c_str() + pos, nullptr, 10));
}

String extractEditCode() {
  if (server.hasHeader("X-Edit-Code")) {
    String headerCode = server.header("X-Edit-Code");
    headerCode.trim();
    if (headerCode.length() > 0) return headerCode;
  }
  if (server.hasArg("code")) {
    String queryCode = server.arg("code");
    queryCode.trim();
    if (queryCode.length() > 0) return queryCode;
  }
  if (server.hasArg("plain")) {
    String bodyCode = extractJsonStringValue(server.arg("plain"), "code");
    bodyCode.trim();
    if (bodyCode.length() > 0) return bodyCode;
  }
  return "";
}

bool isAuthorizedEditRequest() {
  const String code = extractEditCode();
  if (code.length() == 0) {
    sendJsonError(400, "missing_code", "İstek kodu eksik (X-Edit-Code başlığı veya code alanı gerekli)");
    return false;
  }
  if (code != EDIT_MODE_CODE) {
    Serial.println(F("[EDIT] Reddedilen istek: gecersiz kod"));
    sendJsonError(403, "invalid_code", "Geçersiz istek kodu");
    return false;
  }
  return true;
}

bool isValidVenueJson(const String &json) {
  if (json.length() == 0 || json.length() > MAX_VENUE_JSON_BYTES) {
    return false;
  }

  int start = 0;
  int end = static_cast<int>(json.length()) - 1;
  while (start <= end && isspace(static_cast<unsigned char>(json[start]))) start++;
  while (end >= start && isspace(static_cast<unsigned char>(json[end]))) end--;

  if (start >= end || json[start] != '{' || json[end] != '}') {
    return false;
  }

  static constexpr const char *kRequiredKeys[] = {
      "\"venue\"", "\"zones\"", "\"pois\""};
  for (const char *key : kRequiredKeys) {
    if (json.indexOf(key) < 0) return false;
  }
  return true;
}

void initStorage() {
  littleFsReady = LittleFS.begin(true);
  if (!littleFsReady) {
    Serial.println(F("[HATA] LittleFS baslatilamadi, varsayilan PROGMEM verisi kullanilacak"));
    return;
  }

  if (LittleFS.exists(SCENE_FILE_PATH)) {
    File sf = LittleFS.open(SCENE_FILE_PATH, "r");
    if (sf) {
      String savedId = sf.readString();
      sf.close();
      savedId.trim();
      for (uint8_t i = 0; i < DEMO_SCENE_COUNT; ++i) {
        if (savedId == DEMO_SCENES[i].id) {
          activeSceneIndex = i;
          break;
        }
      }
    }
  }
  Serial.printf("[FS]   Aktif demo mekani: %s (%s)\n",
                DEMO_SCENES[activeSceneIndex].id,
                DEMO_SCENES[activeSceneIndex].lcdName);

  if (LittleFS.exists(KARIZMA_FILE_PATH)) {
    File kf = LittleFS.open(KARIZMA_FILE_PATH, "r");
    if (kf) {
      String val = kf.readString();
      kf.close();
      val.trim();
      if (val == "1" || val == "off") {
        karizmaMode = KARIZMA_OFF;
      } else if (val == "2" || val == "focus") {
        karizmaMode = KARIZMA_FOCUS;
      } else {
        karizmaMode = KARIZMA_ON;
      }
    }
  }

  if (LittleFS.exists(VENUE_FILE_PATH)) {
    File f = LittleFS.open(VENUE_FILE_PATH, "r");
    if (f) {
      char head[256];
      const size_t n = f.readBytes(head, sizeof(head) - 1);
      head[n] = '\0';
      f.close();

      const uint32_t parsed = parseDataVersion(String(head));
      if (parsed > 0) currentDataVersion = parsed;
      Serial.printf("[FS]   Kayitli venue.json bulundu (dataVersion=%u)\n",
                    static_cast<unsigned>(currentDataVersion));
    }
  }
}

void checkEditModeTimeout() {
  if (editMode && (millis() - editModeEnteredAt >= EDIT_MODE_TIMEOUT_MS)) {
    editMode = false;
    lcdDirty = true;
    Serial.println(F("[EDIT] Zaman asimi: duzenleme modu kapatildi"));
  }
}

bool writeLcdLine(uint8_t row, const char *text, char *cache) {
  char buf[LCD_COLS + 1];
  const size_t len = strlen(text);
  for (size_t i = 0; i < LCD_COLS; ++i) {
    buf[i] = (i < len) ? text[i] : ' ';
  }
  buf[LCD_COLS] = '\0';

  if (strncmp(buf, cache, LCD_COLS) == 0) {
    return false;
  }
  memcpy(cache, buf, LCD_COLS + 1);
  lcd.setCursor(0, row);
  lcd.print(buf);
  return true;
}

void printLcdToSerial() {
  Serial.println(F("+----------------+"));
  Serial.printf("|%s|\n", lastLcdLine0);
  Serial.printf("|%s|\n", lastLcdLine1);
  Serial.println(F("+----------------+"));
}

void showTempLcdMessage(const char *l0, const char *l1, unsigned long durationMs = LCD_TEMP_MSG_MS) {
  snprintf(tempMsgLine0, sizeof(tempMsgLine0), "%s", l0);
  snprintf(tempMsgLine1, sizeof(tempMsgLine1), "%s", l1);
  tempMsgUntilMs = millis() + durationMs;
  tempMsgActive = true;
  lcdDirty = true;
}

void saveActiveSceneToFs() {
  if (!littleFsReady) return;
  File sf = LittleFS.open(SCENE_FILE_PATH, "w");
  if (sf) {
    sf.print(DEMO_SCENES[activeSceneIndex].id);
    sf.close();
  }
}

void selectDemoScene(uint8_t index) {
  if (index >= DEMO_SCENE_COUNT) return;
  activeSceneIndex = index;
  saveActiveSceneToFs();

  if (littleFsReady) {
    if (LittleFS.exists(VENUE_FILE_PATH)) {
      LittleFS.remove(VENUE_FILE_PATH);
    }
    if (LittleFS.exists(VENUE_EN_FILE_PATH)) {
      LittleFS.remove(VENUE_EN_FILE_PATH);
    }
    if (LittleFS.exists(VENUE_TMP_PATH)) {
      LittleFS.remove(VENUE_TMP_PATH);
    }
  }

  currentDataVersion++;
  editMode = false;
  menuMode = false;
  lcdPage = 0;
  lcdDirty = true;

  Serial.printf("[MENU] Aktif mekan degisti -> %s (%s, dataVersion=%u)\n",
                DEMO_SCENES[activeSceneIndex].id,
                DEMO_SCENES[activeSceneIndex].lcdName,
                static_cast<unsigned>(currentDataVersion));
  showTempLcdMessage("Mekan Secildi:", DEMO_SCENES[activeSceneIndex].lcdName);
}

void resetVenueDataToDefault() {
  if (littleFsReady) {
    if (LittleFS.exists(VENUE_FILE_PATH)) {
      LittleFS.remove(VENUE_FILE_PATH);
    }
    if (LittleFS.exists(VENUE_EN_FILE_PATH)) {
      LittleFS.remove(VENUE_EN_FILE_PATH);
    }
    if (LittleFS.exists(VENUE_TMP_PATH)) {
      LittleFS.remove(VENUE_TMP_PATH);
    }
  }

  currentDataVersion = 1;
  editMode = false;
  lcdDirty = true;
  Serial.printf("[RESET] LittleFS venue.json silindi, aktif demo (%s) verisine donuldu\n",
                DEMO_SCENES[activeSceneIndex].id);
}

void renderClippedText(char *dest, const char *text, int startCol) {
  for (uint8_t i = 0; i < LCD_COLS; ++i) {
    dest[i] = ' ';
  }
  dest[LCD_COLS] = '\0';

  const int len = static_cast<int>(strlen(text));
  for (int i = 0; i < len; ++i) {
    const int col = startCol + i;
    if (col >= 0 && col < LCD_COLS) {
      dest[col] = text[i];
    }
  }
}

void showLcdFrame(const char *line0, const char *line1) {
  const bool changed0 = writeLcdLine(0, line0, lastLcdLine0);
  const bool changed1 = writeLcdLine(1, line1, lastLcdLine1);
  if (changed0 || changed1) {
    printLcdToSerial();
  }
}

void playBootAnimation() {
  // 1. Asama: Ortada "Aciliyor..."
  static constexpr const char *kBootFrames[] = {
      "   Aciliyor.    ",
      "   Aciliyor..   ",
      "   Aciliyor...  ",
  };
  for (const char *frame : kBootFrames) {
    showLcdFrame(frame, "");
    delay(350);
  }

  showLcdFrame("", "");
  delay(120);

  // 2. Asama: Ust satirda soldan "17-Byte" (col 3..9),
  //           alt satirda sagdan "Presents" (col 6..13).
  // Yatay kesisim alani: col 6..9 (tam orta = 7.5).
  constexpr const char *kTopText = "17-Byte";   // 7 karakter -> son konum col 3..9
  constexpr const char *kBotText = "Presents";  // 8 karakter -> son konum col 6..13
  constexpr int kTopStart = -7;
  constexpr int kTopEnd = 3;
  constexpr int kBotStart = 16;
  constexpr int kBotEnd = 6;
  constexpr int kSteps = 10;

  char line0[LCD_COLS + 1];
  char line1[LCD_COLS + 1];
  for (int step = 0; step <= kSteps; ++step) {
    const int topCol = kTopStart + ((kTopEnd - kTopStart) * step) / kSteps;
    const int botCol = kBotStart + ((kBotEnd - kBotStart) * step) / kSteps;
    renderClippedText(line0, kTopText, topCol);
    renderClippedText(line1, kBotText, botCol);
    showLcdFrame(line0, line1);
    delay(BOOT_ANIM_STEP_MS);
  }

  delay(BOOT_SPLASH_HOLD_MS);
}

void initHardware() {
  pinMode(BTN_1_PIN, INPUT_PULLUP);
  pinMode(BTN_2_PIN, INPUT_PULLUP);

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  lcd.init();
  lcd.backlight();
  lcd.clear();

  Serial.printf("[HW]   LCD I2C: SDA=%d SCL=%d Adres=0x%02X | Buton1=%d Buton2=%d\n",
                I2C_SDA_PIN, I2C_SCL_PIN, LCD_I2C_ADDR, BTN_1_PIN, BTN_2_PIN);
  playBootAnimation();
}

// Buton durumunu gunceller; debounce edilmis bir gecis olursa
// justPressed veya justReleased bayraklarini true yapar.
void updateButtonState(ButtonState &btn, unsigned long now, bool &justPressed, bool &justReleased) {
  justPressed = false;
  justReleased = false;

  const bool reading = digitalRead(btn.pin);
  if (reading != btn.lastReading) {
    btn.lastChangeMs = now;
    btn.lastReading = reading;
  }

  if ((now - btn.lastChangeMs) >= BTN_DEBOUNCE_MS && reading != btn.stableState) {
    btn.stableState = reading;
    if (btn.stableState == LOW) {
      btn.pressedAtMs = now;
      btn.longHandled = false;
      justPressed = true;
    } else {
      justReleased = true;
    }
  }
}

void saveKarizmaToFs() {
  if (!littleFsReady) return;
  File kf = LittleFS.open(KARIZMA_FILE_PATH, "w");
  if (kf) {
    kf.print(static_cast<unsigned>(karizmaMode));
    kf.close();
  }
}

void wakeLcdIfSleeping() {
  if (lcdSleeping) {
    lcd.display();
    lcd.backlight();
    lcdSleeping = false;
    lastLcdLine0[0] = '\0';
    lastLcdLine1[0] = '\0';
  }
}

// Sag uzun basma ve iki tus ayni anda basma icin ortak "Sec / Icerige Gir" eylemi
void handleSelectAction(unsigned long now, const char *sourceTag) {
  if (menuMode) {
    selectDemoScene(menuCursor);
    return;
  }

  if (lcdPage == 2) {
    editMode = !editMode;
    if (editMode) {
      editModeEnteredAt = now;
      Serial.printf("[%s] Duzenleme modu ACIK\n", sourceTag);
      showTempLcdMessage("Duzenleme Modu", "ACIK");
    } else {
      Serial.printf("[%s] Duzenleme modu KAPALI\n", sourceTag);
      showTempLcdMessage("Duzenleme Modu", "KAPALI");
    }
    lcdDirty = true;
    return;
  }

  if (lcdPage == 4) {
    karizmaMode = static_cast<KarizmaMode>((static_cast<uint8_t>(karizmaMode) + 1) % KARIZMA_MODE_COUNT);
    saveKarizmaToFs();
    const char *label = karizmaModeLabel(karizmaMode);
    Serial.printf("[%s] Karizma ;) -> %s\n", sourceTag, label);
    showTempLcdMessage("Karizma ;)", label);
    lcdDirty = true;
    return;
  }

  menuMode = true;
  menuCursor = activeSceneIndex;
  tempMsgActive = false;
  lcdDirty = true;
  Serial.printf("[%s] Mekan secim menusu acildi\n", sourceTag);
}

// Sol uzun basma icin ortak "Bir Geri / Iptal" eylemi
void handleBackAction() {
  if (menuMode) {
    menuMode = false;
    lcdDirty = true;
    Serial.println(F("[SOL-UZUN] Mekan secimi iptal edildi, geri donuldu"));
    showTempLcdMessage("Secim iptal", DEMO_SCENES[activeSceneIndex].lcdName);
    return;
  }

  if (lcdPage == 2 && editMode) {
    editMode = false;
    lcdDirty = true;
    Serial.println(F("[SOL-UZUN] Duzenleme modu iptal edildi"));
    showTempLcdMessage("Duzenleme", "Iptal edildi");
    return;
  }

  if (lcdPage != 0) {
    lcdPage = 0;
    lcdDirty = true;
    Serial.println(F("[SOL-UZUN] Ana sayfaya geri donuldu"));
    return;
  }

  lcd.clear();
  lastLcdLine0[0] = '\0';
  lastLcdLine1[0] = '\0';
  Serial.println(F("[SOL-UZUN] Ekran yenilendi"));
  showTempLcdMessage("Ekran yenilendi", DEMO_SCENES[activeSceneIndex].lcdName);
}

void handleButtons() {
  const unsigned long now = millis();
  bool b1Pressed = false, b1Released = false;
  bool b2Pressed = false, b2Released = false;

  updateButtonState(btn1, now, b1Pressed, b1Released);
  updateButtonState(btn2, now, b2Pressed, b2Released);

  const bool b1Down = (btn1.stableState == LOW);
  const bool b2Down = (btn2.stableState == LOW);

  if (b1Pressed || b2Pressed) {
    lastActivityMs = now;
    if (idleScreenActive) {
      idleScreenActive = false;
      wakeLcdIfSleeping();
      lcdPage = 0;
      lcdDirty = true;
      btn1.longHandled = true;
      btn2.longHandled = true;
      Serial.println(F("[LCD] Hareketsizlik ekranindan cikildi"));
      return;
    }
  }

  // Ikisi ayni anda basiliysa: sag uzun basma ile ayni (sec / icerige gir)
  if (b1Down && b2Down && !comboHandled) {
    comboHandled = true;
    btn1.longHandled = true;
    btn2.longHandled = true;
    handleSelectAction(now, "BTN1+2");
    return;
  }

  // Her iki buton birakildiginda combo kilidini sifirla
  if (!b1Down && !b2Down) {
    comboHandled = false;
  }

  // Sol tus (BTN1) uzun basma: bir geri git / secimi iptal et
  if (b1Down && !b2Down && !comboHandled && !btn1.longHandled &&
      (now - btn1.pressedAtMs >= BTN_LONG_PRESS_MS)) {
    btn1.longHandled = true;
    handleBackAction();
  }

  // Sag tus (BTN2) uzun basma: sec / icerige gir / onayla
  if (b2Down && !b1Down && !comboHandled && !btn2.longHandled &&
      (now - btn2.pressedAtMs >= BTN_LONG_PRESS_MS)) {
    btn2.longHandled = true;
    handleSelectAction(now, "SAG-UZUN");
  }

  // Kisa basma:
  // - Menudeysek: secenekler arasi geri / ileri
  // - Normal modda: sayfalar arasi geri / ileri
  if (b1Released && !btn1.longHandled && !comboHandled) {
    tempMsgActive = false;
    if (menuMode) {
      menuCursor = static_cast<uint8_t>((menuCursor + DEMO_SCENE_COUNT - 1) % DEMO_SCENE_COUNT);
      Serial.printf("[MENU] Secenek -> %u/%u (%s)\n",
                    static_cast<unsigned>(menuCursor + 1),
                    static_cast<unsigned>(DEMO_SCENE_COUNT),
                    DEMO_SCENES[menuCursor].lcdName);
    } else {
      lcdPage = static_cast<uint8_t>((lcdPage + LCD_PAGE_COUNT - 1) % LCD_PAGE_COUNT);
      Serial.printf("[BTN1] Onceki sayfa -> %u\n", static_cast<unsigned>(lcdPage));
    }
    lcdDirty = true;
  }

  if (b2Released && !btn2.longHandled && !comboHandled) {
    tempMsgActive = false;
    if (menuMode) {
      menuCursor = static_cast<uint8_t>((menuCursor + 1) % DEMO_SCENE_COUNT);
      Serial.printf("[MENU] Secenek -> %u/%u (%s)\n",
                    static_cast<unsigned>(menuCursor + 1),
                    static_cast<unsigned>(DEMO_SCENE_COUNT),
                    DEMO_SCENES[menuCursor].lcdName);
    } else {
      lcdPage = static_cast<uint8_t>((lcdPage + 1) % LCD_PAGE_COUNT);
      Serial.printf("[BTN2] Sonraki sayfa -> %u\n", static_cast<unsigned>(lcdPage));
    }
    lcdDirty = true;
  }
}

void updateLcd() {
  const unsigned long now = millis();

  if (tempMsgActive && static_cast<long>(now - tempMsgUntilMs) >= 0) {
    tempMsgActive = false;
    lcdDirty = true;
  }

  // 10 sn hareketsizlikten sonra:
  // - ACIK: 17-Byte animasyonu
  // - KAPALI: ekrani kapat
  // - FOCUS: hicbir sey yapma (ekran acik ve sabit kalsin)
  if (!idleScreenActive && !tempMsgActive && karizmaMode != KARIZMA_FOCUS &&
      (now - lastActivityMs >= LCD_IDLE_TIMEOUT_MS)) {
    idleScreenActive = true;
    menuMode = false;
    idleTextCol = 0;
    idleTextDir = 1;
    lastIdleStepMs = now;
    lcdDirty = true;

    if (karizmaMode == KARIZMA_ON) {
      Serial.println(F("[LCD] 10 sn hareketsizlik -> Karizma 17-Byte ekrani"));
    } else {
      lcd.noBacklight();
      lcd.noDisplay();
      lcdSleeping = true;
      Serial.println(F("[LCD] 10 sn hareketsizlik -> Ekran kapatildi"));
    }
  }

  if (idleScreenActive) {
    if (karizmaMode != KARIZMA_ON) {
      return;
    }
    if (!lcdDirty && (now - lastIdleStepMs < LCD_IDLE_ANIM_MS)) {
      return;
    }
    if (!lcdDirty) {
      constexpr int kMaxCol = LCD_COLS - 7;  // "17-Byte" = 7 karakter -> 0..9
      idleTextCol += idleTextDir;
      if (idleTextCol >= kMaxCol) {
        idleTextCol = kMaxCol;
        idleTextDir = -1;
      } else if (idleTextCol <= 0) {
        idleTextCol = 0;
        idleTextDir = 1;
      }
    }
    lastIdleStepMs = now;
    lcdDirty = false;

    char line0[LCD_COLS + 1];
    renderClippedText(line0, "17-Byte", idleTextCol);
    showLcdFrame(line0, "");
    return;
  }

  if (!lcdDirty && (now - lastLcdUpdateMs < LCD_REFRESH_MS)) {
    return;
  }
  lastLcdUpdateMs = now;
  lcdDirty = false;

  char line0[LCD_COLS + 1];
  char line1[LCD_COLS + 1];

  if (tempMsgActive) {
    snprintf(line0, sizeof(line0), "%s", tempMsgLine0);
    snprintf(line1, sizeof(line1), "%s", tempMsgLine1);
  } else if (menuMode) {
    const char activeMark = (menuCursor == activeSceneIndex) ? '*' : ' ';
    snprintf(line0, sizeof(line0), "Mekan Sec [%u/%u]%c",
             static_cast<unsigned>(menuCursor + 1),
             static_cast<unsigned>(DEMO_SCENE_COUNT),
             activeMark);
    snprintf(line1, sizeof(line1), "> %s", DEMO_SCENES[menuCursor].lcdName);
  } else if (lcdPage == 0) {
    snprintf(line0, sizeof(line0), "%s", DEMO_SCENES[activeSceneIndex].lcdName);
    snprintf(line1, sizeof(line1), "%s", WiFi.softAPIP().toString().c_str());
  } else if (lcdPage == 1) {
    const bool customData = littleFsReady && LittleFS.exists(VENUE_FILE_PATH);
    snprintf(line0, sizeof(line0), "Istemci:%u v%u",
             static_cast<unsigned>(WiFi.softAPgetStationNum()),
             static_cast<unsigned>(currentDataVersion));
    snprintf(line1, sizeof(line1), "Cal:%lus %s",
             static_cast<unsigned long>(now / 1000UL),
             customData ? "Ozel" : DEMO_SCENES[activeSceneIndex].shortCode);
  } else if (lcdPage == 2) {
    unsigned long remainingSec = 0;
    if (editMode) {
      const unsigned long elapsed = now - editModeEnteredAt;
      if (elapsed < EDIT_MODE_TIMEOUT_MS) {
        remainingSec = (EDIT_MODE_TIMEOUT_MS - elapsed) / 1000UL;
      }
      snprintf(line0, sizeof(line0), "Duzenleme Modu");
      snprintf(line1, sizeof(line1), "ACIK (%lu sn)", remainingSec);
    } else {
      snprintf(line0, sizeof(line0), "Duzenleme Modu");
      snprintf(line1, sizeof(line1), "KAPALI");
    }
  } else if (lcdPage == 3) {
    snprintf(line0, sizeof(line0), "Mekan Secimi");
    snprintf(line1, sizeof(line1), "> %s", DEMO_SCENES[activeSceneIndex].lcdName);
  } else {
    snprintf(line0, sizeof(line0), "Karizma ;)");
    snprintf(line1, sizeof(line1), "%s", karizmaModeLabel(karizmaMode));
  }

  const bool changed0 = writeLcdLine(0, line0, lastLcdLine0);
  const bool changed1 = writeLcdLine(1, line1, lastLcdLine1);
  if (changed0 || changed1) {
    printLcdToSerial();
  }
}

void handleRoot() {
  sendHtml_P(200, DEBUG_HTML);
}

void handleVenue() {
  const bool en = isEnglishRequest();
  const char *customPath = en ? VENUE_EN_FILE_PATH : VENUE_FILE_PATH;
  const char *langCode = en ? "en" : "tr";

  Serial.printf("[HTTP] GET venue (scene=%s, lang=%s)\n",
                DEMO_SCENES[activeSceneIndex].id, langCode);

  server.sendHeader("Content-Language", langCode);
  if (littleFsReady && LittleFS.exists(customPath)) {
    File f = LittleFS.open(customPath, "r");
    if (f && f.size() > 0) {
      addCommonHeaders();
      server.streamFile(f, JSON_CT);
      f.close();
      return;
    }
    if (f) f.close();
  }
  sendJson_P(200, en ? DEMO_SCENES[activeSceneIndex].jsonEn
                     : DEMO_SCENES[activeSceneIndex].jsonTr);
}

void handleEnterEditMode() {
  if (!isAuthorizedEditRequest()) return;

  editMode = true;
  editModeEnteredAt = millis();
  lcdDirty = true;
  Serial.println(F("[EDIT] Duzenleme modu aktif, client'tan yeni JSON bekleniyor"));

  char body[192];
  snprintf(body, sizeof(body),
           "{\"status\":\"edit_mode\",\"editMode\":true,\"timeoutSec\":%lu,"
           "\"message\":\"Düzenleme modu aktif, yeni JSON bekleniyor\"}",
           static_cast<unsigned long>(EDIT_MODE_TIMEOUT_MS / 1000UL));
  sendJson(200, body);
}

void handleCancelEditMode() {
  if (!isAuthorizedEditRequest()) return;

  editMode = false;
  lcdDirty = true;
  Serial.println(F("[EDIT] Duzenleme modu manuel olarak iptal edildi"));
  sendJson(200, "{\"status\":\"cancelled\",\"editMode\":false}");
}

void handleUpdateVenue() {
  if (!editMode) {
    sendJsonError(409, "not_in_edit_mode",
                  "Önce geçerli istek kodu ile düzenleme moduna girin");
    return;
  }
  if (!littleFsReady) {
    sendJsonError(500, "storage_unavailable", "LittleFS dosya sistemi hazır değil");
    return;
  }
  if (!server.hasArg("plain")) {
    sendJsonError(400, "empty_body", "JSON gövdesi boş");
    return;
  }

  const String &payload = server.arg("plain");
  if (payload.length() > MAX_VENUE_JSON_BYTES) {
    sendJsonError(413, "payload_too_large", "JSON boyutu maksimum sınırı aşıyor");
    return;
  }
  if (!isValidVenueJson(payload)) {
    sendJsonError(400, "invalid_json", "Geçersiz veya eksik venue JSON yapısı");
    return;
  }

  File tmp = LittleFS.open(VENUE_TMP_PATH, "w");
  if (!tmp) {
    sendJsonError(500, "write_failed", "Geçici dosya açılamadı");
    return;
  }
  const size_t written = tmp.print(payload);
  tmp.close();

  if (written != payload.length()) {
    LittleFS.remove(VENUE_TMP_PATH);
    sendJsonError(500, "write_incomplete", "JSON verisi tam olarak yazılamadı");
    return;
  }

  const bool en = isEnglishRequest();
  const char *targetPath = en ? VENUE_EN_FILE_PATH : VENUE_FILE_PATH;

  if (LittleFS.exists(targetPath)) {
    LittleFS.remove(targetPath);
  }
  if (!LittleFS.rename(VENUE_TMP_PATH, targetPath)) {
    LittleFS.remove(VENUE_TMP_PATH);
    sendJsonError(500, "rename_failed", "Yeni venue.json dosyası etkinleştirilemedi");
    return;
  }

  const uint32_t parsedVersion = parseDataVersion(payload);
  currentDataVersion = (parsedVersion > 0) ? parsedVersion : (currentDataVersion + 1);
  editMode = false;
  lcdDirty = true;

  Serial.printf("[EDIT] Yeni %s kaydedildi (%u bayt, dataVersion=%u)\n",
                targetPath, static_cast<unsigned>(written), static_cast<unsigned>(currentDataVersion));

  char resp[192];
  snprintf(resp, sizeof(resp),
           "{\"status\":\"updated\",\"editMode\":false,\"bytes\":%u,\"dataVersion\":%u}",
           static_cast<unsigned>(written), static_cast<unsigned>(currentDataVersion));
  sendJson(200, resp);
}

void handleResetVenue() {
  const String code = extractEditCode();
  if (code.length() > 0 && code != EDIT_MODE_CODE) {
    Serial.println(F("[RESET] Reddedilen istek: gecersiz kod"));
    sendJsonError(403, "invalid_code", "Geçersiz istek kodu");
    return;
  }

  resetVenueDataToDefault();

  char resp[192];
  snprintf(resp, sizeof(resp),
           "{\"ok\":true,\"message\":\"reset_to_default_demo\",\"status\":\"reset\","
           "\"customData\":false,\"dataVersion\":1}");
  sendJson(200, resp);
}

void handleHealth() {
  unsigned long remainingSec = 0;
  if (editMode) {
    const unsigned long elapsed = millis() - editModeEnteredAt;
    if (elapsed < EDIT_MODE_TIMEOUT_MS) {
      remainingSec = (EDIT_MODE_TIMEOUT_MS - elapsed) / 1000UL;
    }
  }
  const bool customData = littleFsReady &&
      (LittleFS.exists(VENUE_FILE_PATH) || LittleFS.exists(VENUE_EN_FILE_PATH));

  char body[352];
  snprintf(body, sizeof(body),
           "{\"status\":\"ok\",\"schemaVersion\":%d,\"dataVersion\":%u,"
           "\"activeScene\":\"%s\",\"supportedLangs\":[\"tr\",\"en\"],"
           "\"editMode\":%s,\"editTimeoutRemainingSec\":%lu,"
           "\"customData\":%s,\"uptimeSec\":%lu,\"clients\":%u,\"freeHeap\":%u}",
           SCHEMA_VERSION, static_cast<unsigned>(currentDataVersion),
           DEMO_SCENES[activeSceneIndex].id,
           editMode ? "true" : "false", remainingSec,
           customData ? "true" : "false",
           static_cast<unsigned long>(millis() / 1000UL),
           static_cast<unsigned>(WiFi.softAPgetStationNum()),
           static_cast<unsigned>(ESP.getFreeHeap()));
  addCommonHeaders();
  server.send(200, JSON_CT, body);
}

void handleOptions() {
  addCommonHeaders();
  server.send(204, "text/plain; charset=utf-8", "");
}

void redirectToPortal() {
  addCommonHeaders();
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/");
  server.send(302, "text/plain; charset=utf-8", "");
}

void handleNotFound() {
  const String uri = server.uri();

  if (uri.startsWith("/api/")) {
    sendJson_P(404, NOT_FOUND_JSON);
    return;
  }
  if (uri == "/favicon.ico") {
    server.send(204);
    return;
  }
  // Captive portal: bilinmeyen tüm adresler ana sayfaya yönlendirilir.
  redirectToPortal();
}

void startAccessPoint() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);

  const bool ok = WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL, 0, AP_MAX_CLIENTS);
  const IPAddress ip = WiFi.softAPIP();

  Serial.println();
  Serial.println(F("=== Deneyap Hastane AP ==="));
  if (!ok) {
    Serial.println(F("[HATA] Erisim noktasi baslatilamadi!"));
  }
  Serial.printf("[AP]   SSID  : %s\n", AP_SSID);
  Serial.printf("[AP]   Sifre : %s\n", AP_PASSWORD);
  Serial.printf("[AP]   IP    : %s\n", ip.toString().c_str());
  Serial.printf("[HTTP] http://%s/\n", ip.toString().c_str());
  Serial.printf("[HTTP] http://%s/api/v1/venue.json\n", ip.toString().c_str());

  // Captive portal: tüm DNS sorgularını bu cihaza yönlendir.
  dnsServer.start(DNS_PORT, "*", ip);
}

void registerRoutes() {
  static const char *headerKeys[] = {"X-Edit-Code", "Accept-Language"};
  server.collectHeaders(headerKeys, 2);

  server.on("/", HTTP_GET, handleRoot);

  server.on("/api/v1/venue", HTTP_GET, handleVenue);
  server.on("/api/v1/venue.json", HTTP_GET, handleVenue);
  server.on("/api/v1/venue", HTTP_POST, handleUpdateVenue);
  server.on("/api/v1/venue", HTTP_PUT, handleUpdateVenue);
  server.on("/api/v1/venue.json", HTTP_POST, handleUpdateVenue);
  server.on("/api/v1/venue.json", HTTP_PUT, handleUpdateVenue);

  server.on("/api/v1/reset", HTTP_POST, handleResetVenue);
  server.on("/api/v1/venue", HTTP_DELETE, handleResetVenue);
  server.on("/api/v1/venue.json", HTTP_DELETE, handleResetVenue);

  server.on("/api/v1/edit-mode", HTTP_POST, handleEnterEditMode);
  server.on("/api/v1/edit-mode", HTTP_DELETE, handleCancelEditMode);
  server.on("/api/v1/health", HTTP_GET, handleHealth);

  server.on("/api/v1/venue", HTTP_OPTIONS, handleOptions);
  server.on("/api/v1/venue.json", HTTP_OPTIONS, handleOptions);
  server.on("/api/v1/reset", HTTP_OPTIONS, handleOptions);
  server.on("/api/v1/edit-mode", HTTP_OPTIONS, handleOptions);
  server.on("/api/v1/health", HTTP_OPTIONS, handleOptions);

  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println(F("[HTTP] Sunucu hazir"));
}

}  // namespace

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(200);

  initHardware();
  initStorage();
  startAccessPoint();
  registerRoutes();
  lastActivityMs = millis();
  lcdDirty = true;
}

void loop() {
  handleButtons();
  checkEditModeTimeout();
  updateLcd();
  dnsServer.processNextRequest();
  server.handleClient();
  delay(1);
}
