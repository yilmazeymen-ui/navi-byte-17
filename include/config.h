#ifndef CONFIG_H
#define CONFIG_H

// --- Seri haberlesme ---
#define SERIAL_BAUD          115200

// --- 2x16 I2C LCD (Deneyap Kart 1A v2: SDA=D10/GPIO47, SCL=D11/GPIO21) ---
#define I2C_SDA_PIN          47             // D10 / SDA (I2C konektoruyle ayni)
#define I2C_SCL_PIN          21             // D11 / SCL (I2C konektoruyle ayni)
#define LCD_I2C_ADDR         0x27
#define LCD_COLS             16
#define LCD_ROWS             2
#define LCD_REFRESH_MS       500UL
#define LCD_TEMP_MSG_MS      1500UL
#define BOOT_ANIM_STEP_MS    85UL
#define BOOT_SPLASH_HOLD_MS  1800UL
#define LCD_IDLE_TIMEOUT_MS  10000UL        // 10 sn hareketsizlik (Karizma: ACIK / KAPALI / FOCUS)
#define LCD_IDLE_ANIM_MS     450UL          // 17-Byte saga-sola kayma hizi

// --- Butonlar (Deneyap Kart 1A v2: D0=GPIO1, D1=GPIO2, INPUT_PULLUP) ---
// Sol tus = BTN_1_PIN, Sag tus = BTN_2_PIN
// Sag uzun veya Ikisi ayni anda = Sec / icerige gir / onayla
// Sol uzun = Bir geri git / secimi iptal et
#define BTN_1_PIN            1              // D0 (GPIO 1) - Sol: kisa geri | uzun geri/iptal
#define BTN_2_PIN            2              // D1 (GPIO 2) - Sag: kisa ileri | uzun sec/onayla
#define BTN_DEBOUNCE_MS      50UL
#define BTN_LONG_PRESS_MS    1000UL

// --- Kablosuz erişim noktası (AP) ---
#define AP_SSID              "Navi-Byte 17"
#define AP_PASSWORD          "deneyap123"   // WPA2, en az 8 karakter
#define AP_CHANNEL           6
#define AP_MAX_CLIENTS       4

// --- HTTP / DNS sunucu ---
#define HTTP_PORT            80
#define DNS_PORT             53

// --- Protokol ---
#define SCHEMA_VERSION       1

// --- Düzenleme Modu & Depolama ---
#define EDIT_MODE_CODE       "12345678"
#define EDIT_MODE_TIMEOUT_MS 120000UL       // 120 saniye
#define VENUE_FILE_PATH      "/venue.json"
#define VENUE_EN_FILE_PATH   "/venue_en.json"
#define SCENE_FILE_PATH      "/scene.txt"
#define DEFAULT_SCENE_INDEX  0              // 0:Hastane, 1:AVM, 2:Belediye, 3:Depo
#define MAX_VENUE_JSON_BYTES 16384          // 16 KB

#endif  // CONFIG_H
