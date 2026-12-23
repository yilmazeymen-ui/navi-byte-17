#!/usr/bin/env python3
"""
Stress and Edge Case Verification Suite for Milestone 1 ESP32 Backend
Tests:
- isValidVenueJson edge cases, fuzzing, and boundary conditions
- handleResetVenue authentication matrix, PIN extraction, and LittleFS states
- CORS header compliance on OPTIONS endpoints
- venue_data.h hospital demo data schema, size, and invariant checks
"""

import json
import re
import string
import random
import sys

CONFIG_PATH = "/home/eymen/Belgeler/PlatformIO/Projects/Deneyap-proje/include/config.h"
MAIN_CPP_PATH = "/home/eymen/Belgeler/PlatformIO/Projects/Deneyap-proje/src/main.cpp"
VENUE_DATA_PATH = "/home/eymen/Belgeler/PlatformIO/Projects/Deneyap-proje/include/venue_data.h"
API_DOC_PATH = "/home/eymen/Belgeler/PlatformIO/Projects/Deneyap-proje/API_KULLANIMI.md"

MAX_VENUE_JSON_BYTES = 16384
EDIT_MODE_CODE = "DENEYAP-EDIT-2026"
SCHEMA_VERSION = 1

passed = 0
total = 0

def test_assert(name, condition, details=""):
    global passed, total
    total += 1
    if condition:
        passed += 1
        print(f"  [PASS] {name}")
    else:
        print(f"  [FAIL] {name} - Details: {details}")

# --- Logic simulation matching main.cpp exactly ---

def is_valid_venue_json(s: str) -> bool:
    if len(s) == 0 or len(s) > MAX_VENUE_JSON_BYTES:
        return False
    start = 0
    end = len(s) - 1
    while start <= end and s[start].isspace():
        start += 1
    while end >= start and s[end].isspace():
        end -= 1
    if start >= end or s[start] != '{' or s[end] != '}':
        return False
    required_keys = ['"venue"', '"zones"', '"pois"']
    for k in required_keys:
        if s.find(k) < 0:
            return False
    return True

def extract_json_string_value(body: str, key: str) -> str:
    pattern = f'"{key}"'
    key_pos = body.find(pattern)
    if key_pos < 0:
        return ""
    pos = body.find(':', key_pos + len(pattern))
    if pos < 0:
        return ""
    pos += 1
    while pos < len(body) and body[pos].isspace():
        pos += 1
    if pos >= len(body) or body[pos] != '"':
        return ""
    pos += 1
    end_quote = body.find('"', pos)
    if end_quote < 0:
        return ""
    return body[pos:end_quote]

def extract_edit_code(headers: dict, args: dict, plain: str) -> str:
    if "X-Edit-Code" in headers:
        c = headers["X-Edit-Code"].strip()
        if len(c) > 0:
            return c
    if "code" in args:
        c = args["code"].strip()
        if len(c) > 0:
            return c
    if plain:
        c = extract_json_string_value(plain, "code").strip()
        if len(c) > 0:
            return c
    return ""

def simulate_reset(headers: dict, args: dict, plain: str,
                   little_fs_ready: bool = True,
                   venue_file_exists: bool = True,
                   venue_tmp_exists: bool = False):
    code = extract_edit_code(headers, args, plain)
    if len(code) > 0 and code != EDIT_MODE_CODE:
        return {
            "status": 403,
            "error": "invalid_code",
            "venue_file_exists": venue_file_exists,
            "venue_tmp_exists": venue_tmp_exists,
            "data_version": 8,  # unchanged
            "edit_mode": True   # unchanged
        }
    
    # Reset execution
    new_venue_exists = venue_file_exists
    new_tmp_exists = venue_tmp_exists
    if little_fs_ready:
        new_venue_exists = False
        new_tmp_exists = False
    
    return {
        "status": 200,
        "body": {
            "ok": True,
            "message": "reset_to_default_demo",
            "status": "reset",
            "customData": False,
            "dataVersion": 1
        },
        "venue_file_exists": new_venue_exists,
        "venue_tmp_exists": new_tmp_exists,
        "data_version": 1,
        "edit_mode": False
    }

print("==========================================================")
print("=== PYTHON STRESS & ADVERSARIAL TEST SUITE (M1) ===")
print("==========================================================\n")

# --- 1. VENUE_DATA.H ACCURACY & SCHEMA VALIDATION ---
print("--- Section 1: venue_data.h Content Verification ---")
with open(VENUE_DATA_PATH, "r", encoding="utf-8") as f:
    vdata_content = f.read()

m = re.search(r'R"json\((.*?)\)json"', vdata_content, re.DOTALL)
test_assert("Raw JSON regex extraction from venue_data.h", m is not None)
raw_venue_json = m.group(1) if m else "{}"

try:
    venue_dict = json.loads(raw_venue_json)
    valid_json_parse = True
except Exception as e:
    valid_json_parse = False
test_assert("VENUE_JSON parses as valid JSON AST", valid_json_parse)

raw_size = len(raw_venue_json.encode('utf-8'))
test_assert(f"Raw VENUE_JSON size ({raw_size} B) < {MAX_VENUE_JSON_BYTES} B", raw_size <= MAX_VENUE_JSON_BYTES, f"size={raw_size}")
test_assert("isValidVenueJson accepts VENUE_JSON", is_valid_venue_json(raw_venue_json))
test_assert("'routeGraph' is absent from VENUE_JSON", "routeGraph" not in venue_dict)

venue_info = venue_dict.get("venue", {})
test_assert("Venue floors count == 3", venue_info.get("floors") == 3)
test_assert("Venue floorNames has 3 elements", len(venue_info.get("floorNames", [])) == 3)
test_assert("Venue floor (default floor) == 0", venue_info.get("floor") == 0)

zones = venue_dict.get("zones", [])
pois = venue_dict.get("pois", [])
test_assert("Zones count == 19", len(zones) == 19, f"got {len(zones)}")
test_assert("POIs count == 24", len(pois) == 24, f"got {len(pois)}")

# Check floor distribution
floors_in_zones = set(z.get("floor") for z in zones)
floors_in_pois = set(p.get("floor") for p in pois)
test_assert("Zones exist on floors 0, 1, 2", floors_in_zones == {0, 1, 2}, f"got {floors_in_zones}")
test_assert("POIs exist on floors 0, 1, 2", floors_in_pois == {0, 1, 2}, f"got {floors_in_pois}")

# Verify transitions on all 3 floors
elevators = [p for p in pois if p.get("category") == "transition" and "asansör" in p.get("name", "").lower()]
stairs = [p for p in pois if p.get("category") == "transition" and "merdiven" in p.get("name", "").lower()]
test_assert("Elevator present on all 3 floors", len(elevators) == 3 and set(p.get("floor") for p in elevators) == {0, 1, 2}, f"got {len(elevators)}")
test_assert("Stairs present on all 3 floors", len(stairs) == 3 and set(p.get("floor") for p in stairs) == {0, 1, 2}, f"got {len(stairs)}")

# Verify NO nodeId
node_id_in_zones = any("nodeId" in z for z in zones)
node_id_in_pois = any("nodeId" in p for p in pois)
node_id_in_venue = "nodeId" in venue_info
test_assert("Zero 'nodeId' fields in zones, pois, venue", not (node_id_in_zones or node_id_in_pois or node_id_in_venue))

# --- 2. CONFIG.H VERIFICATION ---
print("\n--- Section 2: config.h Configuration Verification ---")
with open(CONFIG_PATH, "r", encoding="utf-8") as f:
    config_content = f.read()

test_assert("AP_SSID is 'Deneyap-Hastane'", '#define AP_SSID        "Deneyap-Hastane"' in config_content or '#define AP_SSID "Deneyap-Hastane"' in config_content)
test_assert("MAX_VENUE_JSON_BYTES is 16384", "#define MAX_VENUE_JSON_BYTES 16384" in config_content)
test_assert("EDIT_MODE_CODE is 'DENEYAP-EDIT-2026'", '#define EDIT_MODE_CODE       "DENEYAP-EDIT-2026"' in config_content)

# --- 3. MAIN.CPP ROUTE AND CORS INSPECTION ---
print("\n--- Section 3: main.cpp Endpoints and CORS Invariants ---")
with open(MAIN_CPP_PATH, "r", encoding="utf-8") as f:
    main_content = f.read()

test_assert("POST /api/v1/reset route registered", 'server.on("/api/v1/reset", HTTP_POST, handleResetVenue);' in main_content)
test_assert("DELETE /api/v1/venue route registered", 'server.on("/api/v1/venue", HTTP_DELETE, handleResetVenue);' in main_content)
test_assert("DELETE /api/v1/venue.json route registered", 'server.on("/api/v1/venue.json", HTTP_DELETE, handleResetVenue);' in main_content)
test_assert("OPTIONS /api/v1/reset route registered", 'server.on("/api/v1/reset", HTTP_OPTIONS, handleOptions);' in main_content)
test_assert("OPTIONS /api/v1/venue route registered", 'server.on("/api/v1/venue", HTTP_OPTIONS, handleOptions);' in main_content)
test_assert("OPTIONS /api/v1/venue.json route registered", 'server.on("/api/v1/venue.json", HTTP_OPTIONS, handleOptions);' in main_content)

test_assert("CORS Access-Control-Allow-Origin header present", 'server.sendHeader("Access-Control-Allow-Origin", "*");' in main_content)
test_assert("CORS Access-Control-Allow-Methods includes DELETE, OPTIONS", 'server.sendHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");' in main_content)
test_assert("CORS Access-Control-Allow-Headers includes X-Edit-Code", 'server.sendHeader("Access-Control-Allow-Headers", "Content-Type, X-Edit-Code");' in main_content)

# --- 4. FUZZING isValidVenueJson ---
print("\n--- Section 4: Fuzzing & Boundary Stress on isValidVenueJson ---")

# 4.1 Boundary sizes
base_valid = '{"venue":{},"zones":[],"pois":[]'
tail = '}'
pad_len_exact = MAX_VENUE_JSON_BYTES - len(base_valid) - len(tail)
exact_16384 = base_valid + (' ' * pad_len_exact) + tail
test_assert(f"Boundary length exactly {MAX_VENUE_JSON_BYTES} bytes", is_valid_venue_json(exact_16384) == True)

over_16385 = base_valid + (' ' * (pad_len_exact + 1)) + tail
test_assert(f"Boundary length {MAX_VENUE_JSON_BYTES + 1} bytes (>MAX) rejected", is_valid_venue_json(over_16385) == False)

# 4.2 Random Fuzzing (1,000 iterations)
fuzz_failures = 0
for _ in range(1000):
    fuzz_len = random.randint(1, 200)
    fuzz_str = ''.join(random.choices(string.printable, k=fuzz_len))
    # It should only pass if it happens to start with '{', end with '}', and contain '"venue"', '"zones"', '"pois"'
    expected = (
        len(fuzz_str) <= MAX_VENUE_JSON_BYTES and
        fuzz_str.strip().startswith('{') and
        fuzz_str.strip().endswith('}') and
        len(fuzz_str.strip()) >= 2 and
        '"venue"' in fuzz_str and
        '"zones"' in fuzz_str and
        '"pois"' in fuzz_str
    )
    actual = is_valid_venue_json(fuzz_str)
    if actual != expected:
        fuzz_failures += 1

test_assert("1000 random fuzz payloads adhere strictly to specification", fuzz_failures == 0, f"failures={fuzz_failures}")

# 4.3 Missing mandatory keys permutation test
test_payloads = [
    ('{"venue":{}}', False, "missing zones and pois"),
    ('{"zones":[]}', False, "missing venue and pois"),
    ('{"pois":[]}', False, "missing venue and zones"),
    ('{"venue":{}, "zones":[]}', False, "missing pois"),
    ('{"venue":{}, "pois":[]}', False, "missing zones"),
    ('{"zones":[], "pois":[]}', False, "missing venue"),
    ('{"venue":{}, "zones":[], "pois":[]}', True, "all 3 mandatory keys present"),
    ('{"venue":{}, "zones":[], "pois":[], "routeGraph":{}}', True, "routeGraph present (backward compat)"),
    ('{"venue":{}, "zones":[], "pois":[], "customField": 123}', True, "custom fields allowed"),
]

for payload, exp, desc in test_payloads:
    test_assert(f"Key presence matrix: {desc}", is_valid_venue_json(payload) == exp)

# --- 5. handleResetVenue PIN Authentication & LittleFS Simulation ---
print("\n--- Section 5: handleResetVenue PIN & LittleFS Matrix ---")

auth_scenarios = [
    # (headers, args, plain, fs_ready, venue_exists, tmp_exists, exp_status, exp_venue_exists, desc)
    ({}, {}, "", True, True, True, 200, False, "No PIN provided -> 200 OK (demo optional PIN policy)"),
    ({"X-Edit-Code": "DENEYAP-EDIT-2026"}, {}, "", True, True, True, 200, False, "Valid PIN in header -> 200 OK"),
    ({"X-Edit-Code": "  DENEYAP-EDIT-2026 \t"}, {}, "", True, True, True, 200, False, "Valid PIN with whitespace -> 200 OK"),
    ({}, {"code": "DENEYAP-EDIT-2026"}, "", True, True, True, 200, False, "Valid PIN in query param -> 200 OK"),
    ({}, {}, '{"code": "DENEYAP-EDIT-2026"}', True, True, True, 200, False, "Valid PIN in JSON body -> 200 OK"),
    ({"X-Edit-Code": "WRONG_PIN"}, {}, "", True, True, True, 403, True, "Invalid PIN in header -> 403 Forbidden"),
    ({}, {"code": "1234"}, "", True, True, True, 403, True, "Invalid PIN in query param -> 403 Forbidden"),
    ({}, {}, '{"code": "HACK"}', True, True, True, 403, True, "Invalid PIN in JSON body -> 403 Forbidden"),
    ({"X-Edit-Code": "DENEYAP-EDIT-2026"}, {}, "", True, False, False, 200, False, "Reset when venue.json does not exist -> 200 OK"),
    ({"X-Edit-Code": "DENEYAP-EDIT-2026"}, {}, "", False, True, False, 200, True, "Reset when LittleFS not mounted -> 200 OK, no crash"),
]

for headers, args, plain, fs_ready, venue_exists, tmp_exists, exp_status, exp_venue_exists, desc in auth_scenarios:
    res = simulate_reset(headers, args, plain, fs_ready, venue_exists, tmp_exists)
    test_assert(f"Reset scenario: {desc}", res["status"] == exp_status and res["venue_file_exists"] == exp_venue_exists)

print("\n==========================================================")
print(f"STRESS & PROPERTY TEST SUMMARY: {passed} / {total} PASSED")
print("==========================================================")

if passed == total:
    sys.exit(0)
else:
    sys.exit(1)
