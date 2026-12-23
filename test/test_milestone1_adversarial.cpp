#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <cctype>
#include <cstring>
#include <cstdint>
#include <cstdlib>

// Constants matching config.h
#define EDIT_MODE_CODE       "DENEYAP-EDIT-2026"
#define EDIT_MODE_TIMEOUT_MS 120000UL
#define VENUE_FILE_PATH      "/venue.json"
#define VENUE_TMP_PATH       "/venue.tmp"
#define MAX_VENUE_JSON_BYTES 16384
#define SCHEMA_VERSION       1

// Emulation of Arduino String for exact method behavior
class ArduinoStringEmulator {
public:
    std::string s;

    ArduinoStringEmulator() : s("") {}
    ArduinoStringEmulator(const char* str) : s(str ? str : "") {}
    ArduinoStringEmulator(const std::string& str) : s(str) {}

    size_t length() const { return s.length(); }
    char operator[](size_t idx) const { return s[idx]; }
    const char* c_str() const { return s.c_str(); }

    int indexOf(const char* substr, size_t fromIndex = 0) const {
        size_t pos = s.find(substr, fromIndex);
        if (pos == std::string::npos) return -1;
        return static_cast<int>(pos);
    }

    int indexOf(char c, size_t fromIndex = 0) const {
        size_t pos = s.find(c, fromIndex);
        if (pos == std::string::npos) return -1;
        return static_cast<int>(pos);
    }

    ArduinoStringEmulator substring(size_t from, size_t to) const {
        if (from >= s.length()) return ArduinoStringEmulator("");
        if (to > s.length()) to = s.length();
        if (from >= to) return ArduinoStringEmulator("");
        return ArduinoStringEmulator(s.substr(from, to - from));
    }

    void trim() {
        size_t start = 0;
        while (start < s.length() && isspace(static_cast<unsigned char>(s[start]))) start++;
        size_t end = s.length();
        while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))) end--;
        s = s.substr(start, end - start);
    }

    bool operator==(const char* other) const { return s == other; }
    bool operator!=(const char* other) const { return s != other; }
    bool operator==(const ArduinoStringEmulator& other) const { return s == other.s; }
    bool operator!=(const ArduinoStringEmulator& other) const { return s != other.s; }
};

using String = ArduinoStringEmulator;

// --- SUT (System Under Test) logic directly from main.cpp ---

String extractJsonStringValue(const String &body, const char *key) {
  const std::string pattern_std = std::string("\"") + key + "\"";
  const String pattern(pattern_std);
  const int keyPos = body.indexOf(pattern.c_str());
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

// Mock WebServer environment for testing handleResetVenue
struct MockWebServer {
    String headerEditCode;
    String argCode;
    String argPlain;

    bool hasHeader(const char* name) const {
        return (strcmp(name, "X-Edit-Code") == 0 && headerEditCode.length() > 0);
    }
    String header(const char* name) const {
        if (strcmp(name, "X-Edit-Code") == 0) return headerEditCode;
        return "";
    }
    bool hasArg(const char* name) const {
        if (strcmp(name, "code") == 0) return argCode.length() > 0;
        if (strcmp(name, "plain") == 0) return argPlain.length() > 0;
        return false;
    }
    String arg(const char* name) const {
        if (strcmp(name, "code") == 0) return argCode;
        if (strcmp(name, "plain") == 0) return argPlain;
        return "";
    }
};

MockWebServer server;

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

// Mock LittleFS and response state
struct MockFS {
    bool littleFsReady = true;
    bool venueFileExists = false;
    bool venueTmpExists = false;

    bool exists(const char* path) const {
        if (strcmp(path, VENUE_FILE_PATH) == 0) return venueFileExists;
        if (strcmp(path, VENUE_TMP_PATH) == 0) return venueTmpExists;
        return false;
    }
    bool remove(const char* path) {
        if (!littleFsReady) return false;
        if (strcmp(path, VENUE_FILE_PATH) == 0) {
            venueFileExists = false;
            return true;
        }
        if (strcmp(path, VENUE_TMP_PATH) == 0) {
            venueTmpExists = false;
            return true;
        }
        return false;
    }
} LittleFS;

bool littleFsReady = true;
uint32_t currentDataVersion = 1;
bool editMode = false;
int lastResponseCode = 0;
std::string lastResponseBody = "";
std::string lastError = "";

void sendJson(int code, const std::string &body) {
    lastResponseCode = code;
    lastResponseBody = body;
}

void sendJsonError(int code, const char *err, const char *msg) {
    lastResponseCode = code;
    lastError = err;
    lastResponseBody = std::string("{\"error\":\"") + err + "\",\"message\":\"" + msg + "\"}";
}

void handleResetVenue() {
  const String code = extractEditCode();
  if (code.length() > 0 && code != EDIT_MODE_CODE) {
    sendJsonError(403, "invalid_code", "Geçersiz istek kodu");
    return;
  }

  if (littleFsReady) {
    if (LittleFS.exists(VENUE_FILE_PATH)) {
      LittleFS.remove(VENUE_FILE_PATH);
    }
    if (LittleFS.exists(VENUE_TMP_PATH)) {
      LittleFS.remove(VENUE_TMP_PATH);
    }
  }

  currentDataVersion = 1;
  editMode = false;

  char resp[192];
  snprintf(resp, sizeof(resp),
           "{\"ok\":true,\"message\":\"reset_to_default_demo\",\"status\":\"reset\","
           "\"customData\":false,\"dataVersion\":1}");
  sendJson(200, resp);
}

// --- Test Harness Execution ---

int totalTests = 0;
int passedTests = 0;

void recordResult(const std::string& name, bool pass) {
    totalTests++;
    if (pass) {
        passedTests++;
        std::cout << "  [PASS] " << name << "\n";
    } else {
        std::cout << "  [FAIL] " << name << "\n";
    }
}

int main() {
    std::cout << "====================================================\n";
    std::cout << "=== ADVERSARIAL TEST SUITE: MILESTONE 1 ESP32 ===\n";
    std::cout << "====================================================\n\n";

    // --- 1. isValidVenueJson tests ---
    std::cout << "--- Group 1: isValidVenueJson Edge Cases ---\n";

    // Test 1.1: Standard valid JSON without routeGraph
    {
        String validJson = "{\"venue\":{\"name\":\"Hospital\"},\"zones\":[],\"pois\":[]}";
        recordResult("1.1 Valid JSON without routeGraph passes", isValidVenueJson(validJson) == true);
    }

    // Test 1.2: Valid JSON with routeGraph (backward compat)
    {
        String validWithGraph = "{\"venue\":{},\"zones\":[],\"pois\":[],\"routeGraph\":{\"nodes\":[]}}";
        recordResult("1.2 Valid JSON with routeGraph passes", isValidVenueJson(validWithGraph) == true);
    }

    // Test 1.3: Missing venue
    {
        String missingVenue = "{\"zones\":[],\"pois\":[]}";
        recordResult("1.3 Payload lacking 'venue' fails", isValidVenueJson(missingVenue) == false);
    }

    // Test 1.4: Missing zones
    {
        String missingZones = "{\"venue\":{},\"pois\":[]}";
        recordResult("1.4 Payload lacking 'zones' fails", isValidVenueJson(missingZones) == false);
    }

    // Test 1.5: Missing pois
    {
        String missingPois = "{\"venue\":{},\"zones\":[]}";
        recordResult("1.5 Payload lacking 'pois' fails", isValidVenueJson(missingPois) == false);
    }

    // Test 1.6: Empty string
    {
        String emptyStr = "";
        recordResult("1.6 Empty payload fails", isValidVenueJson(emptyStr) == false);
    }

    // Test 1.7: Whitespace only
    {
        String wsStr = "   \r\n\t  \n  ";
        recordResult("1.7 Whitespace-only payload fails", isValidVenueJson(wsStr) == false);
    }

    // Test 1.8: Empty object {}
    {
        String emptyObj = "{}";
        recordResult("1.8 Empty object '{}' fails", isValidVenueJson(emptyObj) == false);
    }

    // Test 1.9: Trimming with surrounding whitespaces
    {
        String padded = "\r\n  {\"venue\":{},\"zones\":[],\"pois\":[]}  \t\n";
        recordResult("1.9 Whitespace-padded valid JSON passes", isValidVenueJson(padded) == true);
    }

    // Test 1.10: Single open brace
    {
        String singleBrace = "{";
        recordResult("1.10 Single open brace '{' fails", isValidVenueJson(singleBrace) == false);
    }

    // Test 1.11: Single close brace
    {
        String singleClose = "}";
        recordResult("1.11 Single close brace '}' fails", isValidVenueJson(singleClose) == false);
    }

    // Test 1.12: Inverted braces }{
    {
        String inverted = "}{\"venue\":{},\"zones\":[],\"pois\":[]}{";
        recordResult("1.12 Inverted braces fails", isValidVenueJson(inverted) == false);
    }

    // Test 1.13: Exact 16384 bytes limit
    {
        std::string base = "{\"venue\":{},\"zones\":[],\"pois\":[],\"pad\":\"";
        std::string ending = "\"}";
        size_t padSize = MAX_VENUE_JSON_BYTES - base.length() - ending.length();
        std::string exactPayload = base + std::string(padSize, 'x') + ending;
        assert(exactPayload.length() == MAX_VENUE_JSON_BYTES);
        recordResult("1.13 Exact 16384 byte payload passes", isValidVenueJson(String(exactPayload)) == true);
    }

    // Test 1.14: 16385 bytes limit exceed
    {
        std::string base = "{\"venue\":{},\"zones\":[],\"pois\":[],\"pad\":\"";
        std::string ending = "\"}";
        size_t padSize = MAX_VENUE_JSON_BYTES - base.length() - ending.length() + 1;
        std::string overPayload = base + std::string(padSize, 'x') + ending;
        assert(overPayload.length() == MAX_VENUE_JSON_BYTES + 1);
        recordResult("1.14 16385 byte payload (>MAX) fails", isValidVenueJson(String(overPayload)) == false);
    }

    // Test 1.15a: Escaped quotes in JSON string value are correctly rejected
    {
        // In wire bytes: {"dummy":"\"venue\" \"zones\" \"pois\""}
        // The closing quote is preceded by backslash, so exact 7-char sequence "\"venue\"" does not match.
        String escapedInValue = "{\"dummy\":\"\\\"venue\\\" \\\"zones\\\" \\\"pois\\\"\"}";
        recordResult("1.15a Escaped key names in string value are rejected", isValidVenueJson(escapedInValue) == false);
    }

    // Test 1.15b: Words in string value without quotes
    {
        String wordsInValue = "{\"dummy\":\"venue zones pois\"}";
        recordResult("1.15b Key words without quotes in string value are rejected", isValidVenueJson(wordsInValue) == false);
    }

    // Test 1.16: Case sensitivity ("Venue", "Zones", "Pois")
    {
        String upperKeys = "{\"Venue\":{},\"Zones\":[],\"Pois\":[]}";
        recordResult("1.16 Case-mismatched keys fail", isValidVenueJson(upperKeys) == false);
    }

    // Test 1.17: UTF-8 Turkish characters in venue/zone names
    {
        String utf8Json = "{\"venue\":{\"name\":\"Şişli Hamidiye Etfal\"},\"zones\":[{\"name\":\"Çocuk Acil\"}],\"pois\":[{\"name\":\"Danışma & Kayıt\"}]}";
        recordResult("1.17 UTF-8 characters in values pass", isValidVenueJson(utf8Json) == true);
    }

    // --- 2. extractEditCode & PIN Validation ---
    std::cout << "\n--- Group 2: extractEditCode & PIN Validation ---\n";

    // Test 2.1: Header valid PIN
    {
        server = MockWebServer();
        server.headerEditCode = "DENEYAP-EDIT-2026";
        recordResult("2.1 Header PIN extraction", extractEditCode() == "DENEYAP-EDIT-2026");
    }

    // Test 2.2: Header PIN with leading/trailing spaces
    {
        server = MockWebServer();
        server.headerEditCode = "  DENEYAP-EDIT-2026 \t";
        recordResult("2.2 Header PIN trimmed", extractEditCode() == "DENEYAP-EDIT-2026");
    }

    // Test 2.3: Query arg PIN
    {
        server = MockWebServer();
        server.argCode = "DENEYAP-EDIT-2026";
        recordResult("2.3 Query arg PIN extraction", extractEditCode() == "DENEYAP-EDIT-2026");
    }

    // Test 2.4: Body JSON PIN
    {
        server = MockWebServer();
        server.argPlain = "{\"code\": \"DENEYAP-EDIT-2026\"}";
        recordResult("2.4 JSON body PIN extraction", extractEditCode() == "DENEYAP-EDIT-2026");
    }

    // Test 2.5: No PIN anywhere
    {
        server = MockWebServer();
        recordResult("2.5 Empty PIN when none provided", extractEditCode() == "");
    }

    // Test 2.6: Priority: Header precedes Query and Body
    {
        server = MockWebServer();
        server.headerEditCode = "HEADER-PIN";
        server.argCode = "QUERY-PIN";
        server.argPlain = "{\"code\":\"BODY-PIN\"}";
        recordResult("2.6 Header has precedence over query & body", extractEditCode() == "HEADER-PIN");
    }

    // --- 3. handleResetVenue Logic & State Transitions ---
    std::cout << "\n--- Group 3: handleResetVenue Logic & State Transitions ---\n";

    // Test 3.1: Reset with correct PIN
    {
        server = MockWebServer();
        server.headerEditCode = "DENEYAP-EDIT-2026";
        LittleFS.venueFileExists = true;
        LittleFS.venueTmpExists = true;
        littleFsReady = true;
        currentDataVersion = 8;
        editMode = true;

        handleResetVenue();

        bool pass = (lastResponseCode == 200) &&
                    (!LittleFS.venueFileExists) &&
                    (!LittleFS.venueTmpExists) &&
                    (currentDataVersion == 1) &&
                    (!editMode) &&
                    (lastResponseBody.find("\"reset_to_default_demo\"") != std::string::npos);
        recordResult("3.1 Reset with correct PIN succeeds (files removed, dataVersion=1, editMode=false)", pass);
    }

    // Test 3.2: Reset with invalid PIN (Must return 403)
    {
        server = MockWebServer();
        server.headerEditCode = "WRONG-CODE";
        LittleFS.venueFileExists = true;
        currentDataVersion = 8;
        editMode = true;

        handleResetVenue();

        bool pass = (lastResponseCode == 403) &&
                    (lastError == "invalid_code") &&
                    (LittleFS.venueFileExists) &&
                    (currentDataVersion == 8) &&
                    (editMode == true);
        recordResult("3.2 Reset with invalid PIN rejected with 403 (state unchanged)", pass);
    }

    // Test 3.3: Reset with empty/no PIN (Demo mode optional PIN policy)
    {
        server = MockWebServer();
        LittleFS.venueFileExists = true;
        currentDataVersion = 5;
        editMode = true;

        handleResetVenue();

        bool pass = (lastResponseCode == 200) &&
                    (!LittleFS.venueFileExists) &&
                    (currentDataVersion == 1) &&
                    (!editMode);
        recordResult("3.3 Reset without PIN succeeds per API specification", pass);
    }

    // Test 3.4: Reset when venue.json does NOT exist (Non-existent LittleFS file)
    {
        server = MockWebServer();
        server.headerEditCode = "DENEYAP-EDIT-2026";
        LittleFS.venueFileExists = false;
        LittleFS.venueTmpExists = false;
        currentDataVersion = 3;
        editMode = true;

        handleResetVenue();

        bool pass = (lastResponseCode == 200) &&
                    (!LittleFS.venueFileExists) &&
                    (currentDataVersion == 1) &&
                    (!editMode);
        recordResult("3.4 Reset when file does not exist completes gracefully (no crash)", pass);
    }

    // Test 3.5: Reset when LittleFS uninitialized (littleFsReady == false)
    {
        server = MockWebServer();
        server.headerEditCode = "DENEYAP-EDIT-2026";
        littleFsReady = false;
        LittleFS.littleFsReady = false;
        currentDataVersion = 4;
        editMode = true;

        handleResetVenue();

        bool pass = (lastResponseCode == 200) &&
                    (currentDataVersion == 1) &&
                    (!editMode);
        recordResult("3.5 Reset with LittleFS uninitialized succeeds without throwing", pass);
    }

    // Test 3.6: SQL Injection / Adversarial strings in PIN
    {
        server = MockWebServer();
        server.headerEditCode = "' OR '1'='1";
        LittleFS.venueFileExists = true;

        handleResetVenue();

        bool pass = (lastResponseCode == 403) && (lastError == "invalid_code");
        recordResult("3.6 Adversarial string in PIN rejected with 403", pass);
    }

    std::cout << "\n====================================================\n";
    std::cout << "TEST SUMMARY: " << passedTests << " / " << totalTests << " PASSED\n";
    std::cout << "====================================================\n";

    return (passedTests == totalTests) ? 0 : 1;
}
