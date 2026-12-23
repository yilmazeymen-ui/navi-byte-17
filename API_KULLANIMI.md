# Deneyap İç Mekan Rehberi API Kullanım Kılavuzu

Bu doküman, ESP32 üzerinde çalışan yerel mekan verisi sunucusunun HTTP API uç noktalarını, düzenleme modu akışını ve örnek istekleri açıklar.

---

## 1. Bağlantı Bilgileri

- **Wi-Fi Ağ Adı (SSID):** `Deneyap-Hastane`
- **Wi-Fi Şifresi:** `deneyap123`
- **Taban Adres:** `http://192.168.4.1` *(cihazın seri port çıktısında yazan SoftAP IP adresi)*
- **Protokol / Şema Sürümü:** `1` (tüm yanıtlarda `X-Schema-Version: 1` başlığı döner)

### Ortak HTTP Başlıkları (CORS & Önbellek)
Tüm yanıtlar aşağıdaki başlıklarla gönderilir:
- `Cache-Control: no-store, max-age=0`
- `Access-Control-Allow-Origin: *`
- `Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS`
- `Access-Control-Allow-Headers: Content-Type, X-Edit-Code`

---

## 2. Uç Noktalar (Endpoints)

### 2.1. Sunucu ve Düzenleme Modu Durumu
```http
GET /api/v1/health
```

**Örnek Yanıt (`200 OK`):**
```json
{
  "status": "ok",
  "schemaVersion": 1,
  "dataVersion": 1,
  "editMode": false,
  "editTimeoutRemainingSec": 0,
  "customData": false,
  "uptimeSec": 42,
  "clients": 1,
  "freeHeap": 215400
}
```

| Alan | Açıklama |
| --- | --- |
| `editMode` | Sunucunun yeni JSON beklediği düzenleme modunda olup olmadığı |
| `editTimeoutRemainingSec` | Düzenleme modunun otomatik kapanmasına kalan süre (sn) |
| `customData` | `LittleFS` üzerinde özel yüklenmiş `/venue.json` dosyası varsa `true` |
| `dataVersion` | Aktif verinin sürüm numarası |

---

### 2.2. Mekan Verisini Alma
```http
GET /api/v1/venue.json
GET /api/v1/venue
```
LittleFS üzerinde daha önce yüklenmiş özel `/venue.json` varsa onu döner; yoksa cihazın flash belleğindeki varsayılan `VENUE_JSON` verisini döner.

---

### 2.3. Düzenleme Modunu Başlatma
Yeni bir JSON göndermeden önce, özel istek kodu (`EDIT_MODE_CODE`, varsayılan: `DENEYAP-EDIT-2026`) ile düzenleme modunun açılması gerekir.

```http
POST /api/v1/edit-mode
```

İstek kodu aşağıdaki üç yoldan **biriyle** gönderilebilir:
1. **HTTP Başlığı (Önerilen):** `X-Edit-Code: DENEYAP-EDIT-2026`
2. **Sorgu Parametresi:** `/api/v1/edit-mode?code=DENEYAP-EDIT-2026`
3. **JSON Gövdesi:** `{"code": "DENEYAP-EDIT-2026"}`

**Örnek İstek (`curl`):**
```bash
curl -X POST http://192.168.4.1/api/v1/edit-mode \
  -H "X-Edit-Code: DENEYAP-EDIT-2026"
```

**Başarılı Yanıt (`200 OK`):**
```json
{
  "status": "edit_mode",
  "editMode": true,
  "timeoutSec": 120,
  "message": "Düzenleme modu aktif, yeni JSON bekleniyor"
}
```

> **Not:** Düzenleme modu açıldıktan sonra **120 saniye** içinde yeni JSON gönderilmezse otomatik olarak kapanır.

---

### 2.4. Yeni Mekan JSON Yapısını Gönderme
Düzenleme modu aktifken client yeni JSON yapısını gönderebilir:

```http
POST /api/v1/venue.json
PUT  /api/v1/venue.json
POST /api/v1/venue
PUT  /api/v1/venue
```

**Kurallar ve Sınırlar:**
- Sunucu düzenleme modunda olmalıdır (aksi halde `409 Conflict` döner).
- Maksimum gövde boyutu **16384 bayt (16 KB)** ile sınırlıdır.
- JSON `{ ... }` biçiminde olmalı ve şu zorunlu üst düzey anahtarları içermelidir: `"venue"`, `"zones"`, `"pois"`. (`routeGraph` anahtarı kaldırılmıştır ve zorunlu değildir).
- Veri LittleFS (`/venue.json`) üzerine kalıcı olarak kaydedilir; cihaz yeniden başlatılsa bile korunur. Başarılı kayıt sonrası düzenleme modu otomatik kapanır.

**Örnek İstek (`curl`):**
```bash
curl -X PUT http://192.168.4.1/api/v1/venue.json \
  -H "Content-Type: application/json" \
  -d @yeni_venue.json
```

**Başarılı Yanıt (`200 OK`):**
```json
{
  "status": "updated",
  "editMode": false,
  "bytes": 3420,
  "dataVersion": 2
}
```

---

### 2.5. Düzenleme Modunu İptal Etme
Düzenleme modundan veri göndermeden çıkmak için:

```http
DELETE /api/v1/edit-mode
```

**Örnek İstek (`curl`):**
```bash
curl -X DELETE http://192.168.4.1/api/v1/edit-mode \
  -H "X-Edit-Code: DENEYAP-EDIT-2026"
```

**Başarılı Yanıt (`200 OK`):**
```json
{
  "status": "cancelled",
  "editMode": false
}
```

---

### 2.6. Mekan Verisini Sıfırlama (Fabrika Ayarlarına Dönüş)
LittleFS üzerindeki özel `/venue.json` dosyasını silip sunucuyu flash PROGMEM belleğindeki varsayılan 3 katlı demo verisine sıfırlamak için:

```http
POST   /api/v1/reset
DELETE /api/v1/venue
DELETE /api/v1/venue.json
```

**İstek Başlıkları:**
- `X-Edit-Code: DENEYAP-EDIT-2026` *(opsiyonel: demo modunda kodsuz sıfırlama desteklenir; kod verilirse doğrulanır)*

**Örnek İstek (`curl`):**
```bash
curl -X POST http://192.168.4.1/api/v1/reset \
  -H "X-Edit-Code: DENEYAP-EDIT-2026"
```

**Başarılı Yanıt (`200 OK`):**
```json
{
  "ok": true,
  "message": "reset_to_default_demo",
  "status": "reset",
  "customData": false,
  "dataVersion": 1
}
```

Bu işlem LittleFS dosya sistemindeki `/venue.json` dosyasını siler, `currentDataVersion` değerini 1 yapar ve sonraki `GET /api/v1/venue.json` isteklerinde flash bellekte derlenmiş varsayılan 3 katlı hastane verisinin dönmesini sağlar.


---

## 3. Hata Kodları

| HTTP Durumu | `error` Alanı | Açıklama |
| --- | --- | --- |
| `400` | `missing_code` | İstek kodu (`X-Edit-Code` veya `code`) gönderilmedi |
| `400` | `empty_body` | JSON gövdesi boş |
| `400` | `invalid_json` | JSON `{...}` biçiminde değil veya zorunlu alanlardan biri eksik |
| `403` | `invalid_code` | Gönderilen istek kodu hatalı |
| `404` | `not_found` | Bilinmeyen `/api/...` uç noktası |
| `409` | `not_in_edit_mode` | Düzenleme modu aktif değilken JSON yüklenmeye çalışıldı |
| `413` | `payload_too_large` | JSON boyutu `16384` bayt sınırını aşıyor |
| `500` | `storage_unavailable` / `write_failed` / `write_incomplete` / `rename_failed` | LittleFS dosya sistemi yazma hatası |

---

## 4. Örnek Çalışma Akışı (Özet)

1. `GET /api/v1/health` ile bağlantıyı ve mevcut durumu kontrol et.
2. `POST /api/v1/edit-mode` + `X-Edit-Code` ile düzenleme modunu aç.
3. 120 saniye içinde `PUT /api/v1/venue.json` ile yeni JSON yapısını gönder.
4. `GET /api/v1/venue.json` ile güncel verinin döndüğünü doğrula.
5. İstenirse `POST /api/v1/reset` ile fabrika varsayılanı 3 katlı demo verisine sıfırla.
