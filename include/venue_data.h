#ifndef VENUE_DATA_H
#define VENUE_DATA_H

#include <Arduino.h>
#include "venue_data_en.h"

// ---------------------------------------------------------------------------
// Flutter demo modundaki tüm mekan sahneleri (PROGMEM)
// Kaynak: /home/eymen/Belgeler/Deneyap-proje/assets/mock/
//   0: hospital     -> Şehir Hastanesi      (venue.json)
//   1: mall         -> 17-Şurda AVM         (mall.json)
//   2: municipality -> Çanakkale Belediyesi (municipality.json)
//   3: warehouse    -> Çanakkale Deneyap Depo (warehouse.json)
// ---------------------------------------------------------------------------

struct DemoVenueScene {
  const char *id;
  const char *lcdName;    // 2x16 LCD icin ASCII (en fazla 14 karakter)
  const char *shortCode;  // Durum sayfasinda kisa etiket (3 karakter)
  PGM_P jsonTr;
  PGM_P jsonEn;
};

static const char VENUE_HOSPITAL_JSON[] PROGMEM = R"json({
  "schemaVersion": 1,
  "dataVersion": 1,
  "generatedAt": "2026-11-16T00:00:00Z",
  "venue": {
    "id": "hospital-001",
    "name": "Şehir Hastanesi",
    "type": "hospital",
    "floor": 0,
    "floors": 3,
    "size": { "width": 80, "depth": 50, "unit": "m" },
    "entrance": { "x": 40, "y": 0 },
    "checkout": { "x": 45, "y": 8 },
    "floorNames": ["Zemin Kat", "1. Kat", "2. Kat"],
    "quickFilters": [
      { "id": "qf-emerg", "label": "Acil", "category": "emergency", "icon": "local_hospital" },
      { "id": "qf-pharm", "label": "Eczane", "category": "pharmacy", "icon": "local_pharmacy" },
      { "id": "qf-info", "label": "Danışma", "category": "reception", "icon": "info" },
      { "id": "qf-poly", "label": "Poliklinik", "category": "polyclinic", "icon": "medical_services" },
      { "id": "qf-lab", "label": "Laboratuvar", "category": "lab", "icon": "science" },
      { "id": "qf-rad", "label": "Radyoloji", "category": "radiology", "icon": "biotech" }
    ],
    "categoryLabels": {
      "emergency": "Acil Servis",
      "polyclinic": "Poliklinikler",
      "radiology": "Radyoloji",
      "lab": "Laboratuvar",
      "pharmacy": "Eczane",
      "reception": "Danışma & Kayıt",
      "transition": "Geçiş Noktası",
      "inpatient": "Yatan Hasta & Servis",
      "surgery": "Cerrahi & Ameliyathane"
    },
    "terminology": {
      "item": "Birim / Oda",
      "zone": "Bölüm",
      "code": "Oda No"
    }
  },
  "quickFilters": [
    { "id": "qf-emerg", "label": "Acil", "category": "emergency", "icon": "local_hospital" },
    { "id": "qf-pharm", "label": "Eczane", "category": "pharmacy", "icon": "local_pharmacy" },
    { "id": "qf-info", "label": "Danışma", "category": "reception", "icon": "info" },
    { "id": "qf-poly", "label": "Poliklinik", "category": "polyclinic", "icon": "medical_services" },
    { "id": "qf-lab", "label": "Laboratuvar", "category": "lab", "icon": "science" },
    { "id": "qf-rad", "label": "Radyoloji", "category": "radiology", "icon": "biotech" }
  ],
  "categories": [
    { "id": "emergency", "name": "Acil Servis", "color": "#E53935", "icon": "local_hospital" },
    { "id": "polyclinic", "name": "Poliklinikler", "color": "#1E88E5", "icon": "medical_services" },
    { "id": "pharmacy", "name": "Eczane", "color": "#43A047", "icon": "local_pharmacy" },
    { "id": "radiology", "name": "Radyoloji", "color": "#8E24AA", "icon": "biotech" },
    { "id": "lab", "name": "Laboratuvar", "color": "#00ACC1", "icon": "science" },
    { "id": "reception", "name": "Danışma & Kayıt", "color": "#FB8C00", "icon": "info" },
    { "id": "transition", "name": "Geçiş Noktası", "color": "#546E7A", "icon": "stairs" },
    { "id": "inpatient", "name": "Yatan Hasta & Servis", "color": "#3949AB", "icon": "hotel" },
    { "id": "surgery", "name": "Cerrahi & Ameliyathane", "color": "#D81B60", "icon": "health_and_safety" }
  ],
  "zones": [
    { "id": "z-g-emerg", "name": "Acil Servis", "kind": "emergency", "floor": 0, "rect": { "x": 2, "y": 4, "w": 22, "h": 20 } },
    { "id": "z-g-rec", "name": "Ana Giriş & Danışma", "kind": "reception", "floor": 0, "rect": { "x": 30, "y": 4, "w": 20, "h": 12 } },
    { "id": "z-g-pharm", "name": "Eczane", "kind": "pharmacy", "floor": 0, "rect": { "x": 56, "y": 4, "w": 20, "h": 12 } },
    { "id": "z-g-rad", "name": "Radyoloji Bölümü", "kind": "radiology", "floor": 0, "rect": { "x": 2, "y": 28, "w": 26, "h": 18 } },
    { "id": "z-g-cafe", "name": "Kafeterya", "kind": "cafe", "floor": 0, "rect": { "x": 56, "y": 28, "w": 20, "h": 18 } },
    { "id": "z-g-elev", "name": "Merkez Asansör", "kind": "elevator", "floor": 0, "rect": { "x": 36, "y": 22, "w": 8, "h": 8 } },
    { "id": "z-g-stairs", "name": "Doğu Merdiven", "kind": "stairs", "floor": 0, "rect": { "x": 46, "y": 22, "w": 6, "h": 8 } },

    { "id": "z-f1-poly-w", "name": "Batı Poliklinikleri", "kind": "polyclinic", "floor": 1, "rect": { "x": 2, "y": 4, "w": 26, "h": 20 } },
    { "id": "z-f1-poly-e", "name": "Doğu Poliklinikleri", "kind": "polyclinic", "floor": 1, "rect": { "x": 52, "y": 4, "w": 26, "h": 20 } },
    { "id": "z-f1-lab", "name": "Merkez Laboratuvarı", "kind": "lab", "floor": 1, "rect": { "x": 2, "y": 28, "w": 26, "h": 18 } },
    { "id": "z-f1-wait", "name": "Bekleme Salonu", "kind": "waiting", "floor": 1, "rect": { "x": 52, "y": 28, "w": 26, "h": 18 } },
    { "id": "z-f1-elev", "name": "Merkez Asansör", "kind": "elevator", "floor": 1, "rect": { "x": 36, "y": 22, "w": 8, "h": 8 } },
    { "id": "z-f1-stairs", "name": "Doğu Merdiven", "kind": "stairs", "floor": 1, "rect": { "x": 46, "y": 22, "w": 6, "h": 8 } },

    { "id": "z-f2-surg", "name": "Cerrahi & Ameliyathaneler", "kind": "surgery", "floor": 2, "rect": { "x": 2, "y": 4, "w": 28, "h": 22 } },
    { "id": "z-f2-icu", "name": "Yoğun Bakım Ünitesi", "kind": "icu", "floor": 2, "rect": { "x": 50, "y": 4, "w": 28, "h": 22 } },
    { "id": "z-f2-inpat", "name": "Yatan Hasta Servisi", "kind": "inpatient", "floor": 2, "rect": { "x": 2, "y": 28, "w": 30, "h": 18 } },
    { "id": "z-f2-doc", "name": "Doktor & Hemşire Odası", "kind": "staff", "floor": 2, "rect": { "x": 48, "y": 28, "w": 30, "h": 18 } },
    { "id": "z-f2-elev", "name": "Merkez Asansör", "kind": "elevator", "floor": 2, "rect": { "x": 36, "y": 22, "w": 8, "h": 8 } },
    { "id": "z-f2-stairs", "name": "Doğu Merdiven", "kind": "stairs", "floor": 2, "rect": { "x": 46, "y": 22, "w": 6, "h": 8 } }
  ],
  "pois": [
    { "id": "p-001", "name": "Acil Triyaj", "category": "emergency", "zoneId": "z-g-emerg", "floor": 0, "x": 8, "y": 10, "tags": ["acil", "triyaj", "kırmızı alan"], "details": "7/24 açık ilk değerlendirme noktası. Hastalar aciliyet durumuna göre kırmızı, sarı ve yeşil alanlara yönlendirilir." },
    { "id": "p-002", "name": "Acil Müdahale Odası", "category": "emergency", "zoneId": "z-g-emerg", "floor": 0, "x": 16, "y": 14, "tags": ["acil", "travma", "müdahale"], "details": "Nöbetçi Acil Tıp Uzmanı gözetiminde travma, pansuman, enjeksiyon ve acil stabilizasyon işlemleri 7/24 yapılır." },
    { "id": "p-003", "name": "Hasta Kabul & Danışma", "category": "reception", "zoneId": "z-g-rec", "floor": 0, "x": 40, "y": 8, "tags": ["danışma", "kayıt", "kabul"], "details": "Randevu doğrulama, poliklinik kaydı, kimlik/SGK işlemleri ve ziyaretçi yönlendirme hizmetleri. Çalışma saatleri: 07:30–17:00." },
    { "id": "p-004", "name": "Hastane Eczanesi", "category": "pharmacy", "zoneId": "z-g-pharm", "floor": 0, "x": 64, "y": 8, "tags": ["eczane", "ilaç", "reçete"], "details": "Sorumlu Ecz. Selin Kaya. Yatan hasta ilaç temini, e-reçete danışmanlığı ve tıbbi sarf malzeme teslimi. Saatler: 08:00–18:00." },
    { "id": "p-005", "name": "Röntgen (X-Ray)", "category": "radiology", "zoneId": "z-g-rad", "floor": 0, "x": 8, "y": 34, "tags": ["röntgen", "x-ray", "radyoloji"], "details": "Dijital akciğer, kemik ve eklem grafisi çekimleri. Çekim öncesi metal takıları çıkarınız; hamilelik şüphesini teknisyene bildiriniz." },
    { "id": "p-006", "name": "MR Görüntüleme", "category": "radiology", "zoneId": "z-g-rad", "floor": 0, "x": 20, "y": 38, "tags": ["mr", "emar", "radyoloji"], "details": "1.5 Tesla kapalı MR ünitesi. Randevudan 15 dk önce hazır bulununuz; kalp pili veya metal implant varsa mutlaka bildiriniz." },
    { "id": "p-007", "name": "Merkez Asansör (Zemin)", "category": "transition", "zoneId": "z-g-elev", "floor": 0, "x": 40, "y": 26, "tags": ["asansör", "kat geçişi", "1. kat", "2. kat"], "details": "Zemin, 1. Kat ve 2. Kat arası engelli ve sedye erişimine uygun ana asansör." },
    { "id": "p-008", "name": "Doğu Merdiven (Zemin)", "category": "transition", "zoneId": "z-g-stairs", "floor": 0, "x": 49, "y": 26, "tags": ["merdiven", "kat geçişi"], "details": "Tüm katlara doğrudan erişim sağlayan doğu kanadı merdiveni ve acil çıkış hattı." },

    { "id": "p-101", "name": "Dahiliye Polikliniği", "category": "polyclinic", "zoneId": "z-f1-poly-w", "floor": 1, "x": 8, "y": 10, "tags": ["dahiliye", "iç hastalıkları", "muayene"], "details": "Uzm. Dr. Ahmet Yılmaz • Hafta içi 08:30–16:30. İç hastalıkları muayenesi, diyabet, tansiyon ve kronik hastalık takibi yapılır." },
    { "id": "p-102", "name": "Kardiyoloji Polikliniği", "category": "polyclinic", "zoneId": "z-f1-poly-w", "floor": 1, "x": 18, "y": 12, "tags": ["kardiyoloji", "kalp", "eko"], "details": "Doç. Dr. Zeynep Demir • Hafta içi 09:00–16:00. EKG, ekokardiyografi (EKO), efor testi ve ritim holter değerlendirmesi." },
    { "id": "p-103", "name": "Göz Hastalıkları", "category": "polyclinic", "zoneId": "z-f1-poly-e", "floor": 1, "x": 60, "y": 10, "tags": ["göz", "oftalmoloji"], "details": "Uzm. Dr. Murat Şahin • 08:30–16:30. Görme keskinliği, göz tansiyonu ölçümü, katarakt ve retina muayenesi yapılır." },
    { "id": "p-104", "name": "KBB Polikliniği", "category": "polyclinic", "zoneId": "z-f1-poly-e", "floor": 1, "x": 70, "y": 14, "tags": ["kbb", "kulak burun boğaz"], "details": "Uzm. Dr. Elif Arslan • 08:30–16:30. Kulak, burun, boğaz muayenesi, işitme testi (odyometri) ve endoskopik değerlendirme." },
    { "id": "p-105", "name": "Kan Alma Birimi", "category": "lab", "zoneId": "z-f1-lab", "floor": 1, "x": 8, "y": 34, "tags": ["kan alma", "tahlil", "test"], "details": "Çalışma saatleri: 07:30–15:30. Açlık gerektiren tahliller için 8–12 saat aç kalmanız önerilir; sonuçlar e-Nabız üzerinden yayınlanır." },
    { "id": "p-106", "name": "Biyokimya Laboratuvarı", "category": "lab", "zoneId": "z-f1-lab", "floor": 1, "x": 20, "y": 38, "tags": ["laboratuvar", "biyokimya"], "details": "Rutin biyokimya, hormon, hemogram ve idrar analizleri. Acil örnekler 45 dakika, rutin tahliller aynı gün içinde sonuçlanır." },
    { "id": "p-107", "name": "Merkez Asansör (1. Kat)", "category": "transition", "zoneId": "z-f1-elev", "floor": 1, "x": 40, "y": 26, "tags": ["asansör", "kat geçişi", "zemin", "2. kat"], "details": "Zemin Kat (Acil, Radyoloji, Eczane) ve 2. Kat (Cerrahi, Servisler) bağlantısı." },
    { "id": "p-108", "name": "Doğu Merdiven (1. Kat)", "category": "transition", "zoneId": "z-f1-stairs", "floor": 1, "x": 49, "y": 26, "tags": ["merdiven", "kat geçişi"], "details": "Poliklinikler katından Zemin ve 2. Kata hızlı yaya geçişi." },

    { "id": "p-201", "name": "Genel Cerrahi Polikliniği", "category": "polyclinic", "zoneId": "z-f2-surg", "floor": 2, "x": 10, "y": 10, "tags": ["cerrahi", "ameliyat"], "details": "Prof. Dr. Kemal Aydın • 09:00–16:00. Ameliyat öncesi değerlendirme, kontrol muayenesi ve küçük cerrahi işlemler." },
    { "id": "p-202", "name": "Ameliyathane 1", "category": "surgery", "zoneId": "z-f2-surg", "floor": 2, "x": 22, "y": 14, "tags": ["ameliyathane", "operasyon"], "details": "Steril cerrahi operasyon alanı. Yalnızca yetkili sağlık personeli girebilir; hasta yakınları 2. kat bekleme alanında bilgilendirilir." },
    { "id": "p-203", "name": "Koroner Yoğun Bakım", "category": "inpatient", "zoneId": "z-f2-icu", "floor": 2, "x": 60, "y": 12, "tags": ["yoğun bakım", "reanimasyon"], "details": "24 saat ileri kalp monitörizasyonu. Hasta yakınları için bilgilendirme saatleri her gün 13:00–14:00 arasındadır." },
    { "id": "p-204", "name": "Yatan Hasta Odası 201", "category": "inpatient", "zoneId": "z-f2-inpat", "floor": 2, "x": 10, "y": 34, "tags": ["oda 201", "yatan hasta"], "details": "Tek kişilik servis odası, refakatçi koltuğu ve hemşire çağrı sistemi mevcuttur. Ziyaret saatleri: 12:00–14:00 ve 18:00–20:00." },
    { "id": "p-205", "name": "Yatan Hasta Odası 202", "category": "inpatient", "zoneId": "z-f2-inpat", "floor": 2, "x": 22, "y": 34, "tags": ["oda 202", "yatan hasta"], "details": "Çift kişilik servis odası. Ziyaret saatleri 12:00–14:00 ve 18:00–20:00; en fazla 2 ziyaretçi kabul edilir." },
    { "id": "p-206", "name": "Çocuk Sağlığı & Pediatri", "category": "polyclinic", "zoneId": "z-f2-inpat", "floor": 2, "x": 16, "y": 42, "tags": ["çocuk", "pediatri"], "details": "Uzm. Dr. Deniz Koç • 08:30–16:30. 0–18 yaş çocuk muayenesi, büyüme-gelişme takibi ve aşı danışmanlığı." },
    { "id": "p-207", "name": "Merkez Asansör (2. Kat)", "category": "transition", "zoneId": "z-f2-elev", "floor": 2, "x": 40, "y": 26, "tags": ["asansör", "kat geçişi", "zemin", "1. kat"], "details": "2. Kattan Poliklinikler (1. Kat) ve Ana Giriş/Acil (Zemin Kat) katlarına iniş." },
    { "id": "p-208", "name": "Doğu Merdiven (2. Kat)", "category": "transition", "zoneId": "z-f2-stairs", "floor": 2, "x": 49, "y": 26, "tags": ["merdiven", "kat geçişi"], "details": "Servis katından 1. Kat ve Zemin Kata doğrudan yaya erişimi." }
  ]
})json";

static const char VENUE_MALL_JSON[] PROGMEM = R"json({
  "schemaVersion": 1,
  "dataVersion": 1,
  "generatedAt": "2026-12-10T00:00:00Z",
  "venue": {
    "id": "mall-001",
    "name": "17-Şurda AVM",
    "type": "mall",
    "floor": 0,
    "floors": 3,
    "size": { "width": 100, "depth": 60, "unit": "m" },
    "entrance": { "x": 50, "y": 0 },
    "checkout": { "x": 58, "y": 6 },
    "floorNames": ["Zemin Kat", "1. Kat", "2. Kat"],
    "quickFilters": [
      { "id": "qf-fashion", "label": "Giyim", "category": "fashion", "icon": "shopping_bag" },
      { "id": "qf-food", "label": "Yeme-İçme", "category": "food", "icon": "restaurant" },
      { "id": "qf-tech", "label": "Teknoloji", "category": "electronics", "icon": "devices" },
      { "id": "qf-cinema", "label": "Sinema", "category": "cinema", "icon": "movie" },
      { "id": "qf-grocery", "label": "Market", "category": "grocery", "icon": "shopping_cart" },
      { "id": "qf-info", "label": "Danışma", "category": "reception", "icon": "info" }
    ],
    "categoryLabels": {
      "fashion": "Giyim & Moda",
      "cosmetics": "Kozmetik & Aksesuar",
      "grocery": "Hipermarket",
      "cafe": "Kafe & Pastane",
      "electronics": "Teknoloji & Elektronik",
      "sports": "Spor & Outdoor",
      "home_living": "Ev & Yaşam",
      "books": "Kitap & Kırtasiye",
      "kids": "Çocuk & Eğlence",
      "cinema": "Sinema",
      "food": "Yeme-İçme",
      "reception": "Danışma & Hizmet",
      "transition": "Kat Geçişi"
    },
    "terminology": {
      "item": "Mağaza / Nokta",
      "zone": "Alan",
      "code": "Kapı No"
    }
  },
  "zones": [
    { "id": "z-g-fashion-w", "name": "Moda & Giyim Koridoru", "kind": "fashion", "floor": 0, "rect": { "x": 2, "y": 4, "w": 30, "h": 22 } },
    { "id": "z-g-info", "name": "Ana Giriş & Danışma", "kind": "reception", "floor": 0, "rect": { "x": 38, "y": 4, "w": 24, "h": 12 } },
    { "id": "z-g-cosmetics", "name": "Kozmetik & Aksesuar", "kind": "cosmetics", "floor": 0, "rect": { "x": 68, "y": 4, "w": 30, "h": 22 } },
    { "id": "z-g-market", "name": "Hipermarket", "kind": "grocery", "floor": 0, "rect": { "x": 2, "y": 32, "w": 34, "h": 24 } },
    { "id": "z-g-cafe", "name": "Giriş Kafe & Pastane", "kind": "cafe", "floor": 0, "rect": { "x": 66, "y": 32, "w": 32, "h": 24 } },
    { "id": "z-g-elev", "name": "Merkez Asansör", "kind": "elevator", "floor": 0, "rect": { "x": 42, "y": 24, "w": 8, "h": 8 } },
    { "id": "z-g-stairs", "name": "Yürüyen Merdiven", "kind": "stairs", "floor": 0, "rect": { "x": 52, "y": 24, "w": 8, "h": 8 } },

    { "id": "z-f1-tech", "name": "Teknoloji & Elektronik", "kind": "electronics", "floor": 1, "rect": { "x": 2, "y": 4, "w": 34, "h": 22 } },
    { "id": "z-f1-sports", "name": "Spor & Outdoor", "kind": "sports", "floor": 1, "rect": { "x": 64, "y": 4, "w": 34, "h": 22 } },
    { "id": "z-f1-home", "name": "Ev & Yaşam", "kind": "home_living", "floor": 1, "rect": { "x": 2, "y": 32, "w": 34, "h": 24 } },
    { "id": "z-f1-books", "name": "Kitap, Hobi & Çocuk", "kind": "books", "floor": 1, "rect": { "x": 64, "y": 32, "w": 34, "h": 24 } },
    { "id": "z-f1-elev", "name": "Merkez Asansör", "kind": "elevator", "floor": 1, "rect": { "x": 42, "y": 24, "w": 8, "h": 8 } },
    { "id": "z-f1-stairs", "name": "Yürüyen Merdiven", "kind": "stairs", "floor": 1, "rect": { "x": 52, "y": 24, "w": 8, "h": 8 } },

    { "id": "z-f2-cinema", "name": "Sinema Salonu", "kind": "cinema", "floor": 2, "rect": { "x": 2, "y": 4, "w": 36, "h": 24 } },
    { "id": "z-f2-food", "name": "Yemek Katı", "kind": "food", "floor": 2, "rect": { "x": 60, "y": 4, "w": 38, "h": 24 } },
    { "id": "z-f2-play", "name": "Eğlence & Oyun Alanı", "kind": "kids", "floor": 2, "rect": { "x": 2, "y": 34, "w": 36, "h": 22 } },
    { "id": "z-f2-terrace", "name": "Teras Kafeler & Hizmet", "kind": "cafe", "floor": 2, "rect": { "x": 62, "y": 34, "w": 36, "h": 22 } },
    { "id": "z-f2-elev", "name": "Merkez Asansör", "kind": "elevator", "floor": 2, "rect": { "x": 42, "y": 24, "w": 8, "h": 8 } },
    { "id": "z-f2-stairs", "name": "Yürüyen Merdiven", "kind": "stairs", "floor": 2, "rect": { "x": 52, "y": 24, "w": 8, "h": 8 } }
  ],
  "pois": [
    { "id": "m-001", "name": "Danışma & Kayıp Eşya", "category": "reception", "zoneId": "z-g-info", "floor": 0, "aisle": "Z-01", "x": 50, "y": 10, "tags": ["danışma", "kayıp eşya", "tekerlekli sandalye", "bebek arabası"], "details": "10:00–22:00 saatleri arasında ziyaretçi yönlendirme, kayıp eşya teslimi, ücretsiz bebek arabası ve tekerlekli sandalye temini." },
    { "id": "m-002", "name": "LC Waikiki", "category": "fashion", "zoneId": "z-g-fashion-w", "floor": 0, "aisle": "Z-12", "x": 10, "y": 12, "tags": ["giyim", "moda", "kadın", "erkek", "çocuk"], "details": "Kadın, erkek, çocuk ve bebek giyim koleksiyonları. Çalışma saatleri: 10:00–22:00." },
    { "id": "m-003", "name": "Mavi", "category": "fashion", "zoneId": "z-g-fashion-w", "floor": 0, "aisle": "Z-15", "x": 24, "y": 18, "tags": ["jean", "denim", "giyim", "moda"], "details": "Jean, günlük giyim ve sezon aksesuarları. Mağaza içi paça tadilat hizmeti sunulur. Saatler: 10:00–22:00." },
    { "id": "m-004", "name": "Gratis", "category": "cosmetics", "zoneId": "z-g-cosmetics", "floor": 0, "aisle": "Z-24", "x": 76, "y": 12, "tags": ["kozmetik", "kişisel bakım", "parfüm", "makyaj"], "details": "Kişisel bakım, cilt bakımı, makyaj ürünleri ve parfümeri. Saatler: 10:00–22:00." },
    { "id": "m-005", "name": "Atasun Optik", "category": "cosmetics", "zoneId": "z-g-cosmetics", "floor": 0, "aisle": "Z-27", "x": 88, "y": 19, "tags": ["gözlük", "optik", "güneş gözlüğü", "lens"], "details": "Numaralı gözlük, güneş gözlüğü ve kontakt lens çeşitleri; ücretsiz gözlük bakımı ve vida ayarı. Saatler: 10:00–22:00." },
    { "id": "m-006", "name": "Migros Hipermarket", "category": "grocery", "zoneId": "z-g-market", "floor": 0, "aisle": "Z-30", "x": 18, "y": 44, "tags": ["market", "süpermarket", "gıda", "manav", "kasap"], "details": "Taze meyve-sebze, fırın, kasap, şarküteri ve günlük ev ihtiyaçları. Otopark asansörüne doğrudan bağlantı mevcuttur. Saatler: 09:00–22:00." },
    { "id": "m-007", "name": "Kahve Dünyası", "category": "cafe", "zoneId": "z-g-cafe", "floor": 0, "aisle": "Z-38", "x": 80, "y": 44, "tags": ["kahve", "çikolata", "kafe", "tatlı", "pastane"], "details": "Türk kahvesi, espresso bazlı içecekler, el yapımı çikolata ve unlu mamuller. Açık oturma alanı mevcuttur. Saatler: 09:30–22:00." },
    { "id": "m-008", "name": "Merkez Asansör (Zemin)", "category": "transition", "zoneId": "z-g-elev", "floor": 0, "x": 46, "y": 28, "tags": ["asansör", "kat geçişi", "1. kat", "2. kat", "otopark"], "details": "Kapalı otopark, Zemin Kat, 1. Kat ve 2. Kat arası engelsiz panoramik asansör." },
    { "id": "m-009", "name": "Yürüyen Merdiven (Zemin)", "category": "transition", "zoneId": "z-g-stairs", "floor": 0, "x": 56, "y": 28, "tags": ["merdiven", "yürüyen merdiven", "kat geçişi"], "details": "Ana atriumdan 1. Kat ve 2. Kata çift yönlü yürüyen merdiven erişimi." },

    { "id": "m-101", "name": "Teknosa", "category": "electronics", "zoneId": "z-f1-tech", "floor": 1, "aisle": "1-04", "x": 12, "y": 14, "tags": ["teknoloji", "telefon", "bilgisayar", "televizyon", "elektronik"], "details": "Akıllı telefon, dizüstü bilgisayar, TV, küçük ev aletleri ve teknik destek masası. Saatler: 10:00–22:00." },
    { "id": "m-102", "name": "MediaMarkt", "category": "electronics", "zoneId": "z-f1-tech", "floor": 1, "aisle": "1-08", "x": 27, "y": 16, "tags": ["elektronik", "beyaz eşya", "oyun konsolu", "kulaklık"], "details": "Tüketici elektroniği, beyaz eşya, fotoğraf makineleri ve oyun ekipmanları. Saatler: 10:00–22:00." },
    { "id": "m-103", "name": "Decathlon", "category": "sports", "zoneId": "z-f1-sports", "floor": 1, "aisle": "1-14", "x": 74, "y": 14, "tags": ["spor", "kamp", "bisiklet", "koşu", "outdoor"], "details": "Kamp, doğa yürüyüşü, fitness, bisiklet ve takım sporları ekipmanları. Bisiklet bakım atölyesi bulunur. Saatler: 10:00–22:00." },
    { "id": "m-104", "name": "Intersport", "category": "sports", "zoneId": "z-f1-sports", "floor": 1, "aisle": "1-18", "x": 90, "y": 16, "tags": ["spor ayakkabı", "tekstil", "fitness"], "details": "Koşu ayakkabıları, spor tekstili ve antrenman aksesuarları. Saatler: 10:00–22:00." },
    { "id": "m-105", "name": "Karaca Home", "category": "home_living", "zoneId": "z-f1-home", "floor": 1, "aisle": "1-22", "x": 16, "y": 44, "tags": ["ev", "mutfak", "sofra", "nevresim", "çeyiz"], "details": "Mutfak gereçleri, yemek takımları, küçük ev aletleri ve ev tekstili. Saatler: 10:00–22:00." },
    { "id": "m-106", "name": "D&R Kitap & Müzik", "category": "books", "zoneId": "z-f1-books", "floor": 1, "aisle": "1-30", "x": 74, "y": 42, "tags": ["kitap", "kırtasiye", "plak", "hobi", "kültür"], "details": "Edebiyat, çocuk kitapları, kırtasiye, kutu oyunları ve müzik albümleri. Saatler: 10:00–22:00." },
    { "id": "m-107", "name": "Toyzz Shop", "category": "kids", "zoneId": "z-f1-books", "floor": 1, "aisle": "1-33", "x": 88, "y": 46, "tags": ["oyuncak", "çocuk", "lego", "hediye"], "details": "Her yaş grubuna uygun eğitici oyuncaklar, yapım setleri ve bebek ürünleri. Saatler: 10:00–22:00." },
    { "id": "m-108", "name": "Merkez Asansör (1. Kat)", "category": "transition", "zoneId": "z-f1-elev", "floor": 1, "x": 46, "y": 28, "tags": ["asansör", "kat geçişi", "zemin", "2. kat"], "details": "Zemin Kat (Moda, Hipermarket) ve 2. Kat (Sinema, Yemek Katı) bağlantısı." },
    { "id": "m-109", "name": "Yürüyen Merdiven (1. Kat)", "category": "transition", "zoneId": "z-f1-stairs", "floor": 1, "x": 56, "y": 28, "tags": ["merdiven", "yürüyen merdiven", "kat geçişi"], "details": "1. Kattan Zemin ve 2. Kata doğrudan geçiş." },

    { "id": "m-201", "name": "Paribu Cineverse", "category": "cinema", "zoneId": "z-f2-cinema", "floor": 2, "aisle": "2-01", "x": 20, "y": 16, "tags": ["sinema", "film", "imax", "bilet"], "details": "8 salonlu sinema kompleksi ve IMAX salonu. Gişe ve büfe 10:30–23:00 saatleri arasında açıktır." },
    { "id": "m-202", "name": "Köfteci Yusuf", "category": "food", "zoneId": "z-f2-food", "floor": 2, "aisle": "2-12", "x": 70, "y": 14, "tags": ["yemek", "köfte", "ızgara", "restoran"], "details": "Izgara köfte, döner, çorba ve kahvaltı servisi. Geniş aile oturma alanı mevcuttur. Saatler: 10:00–22:00." },
    { "id": "m-203", "name": "HD İskender", "category": "food", "zoneId": "z-f2-food", "floor": 2, "aisle": "2-15", "x": 86, "y": 14, "tags": ["iskender", "döner", "yemek", "restoran"], "details": "Geleneksel iskender kebap ve sıcak pide çeşitleri. Saatler: 10:00–22:00." },
    { "id": "m-204", "name": "Popeyes", "category": "food", "zoneId": "z-f2-food", "floor": 2, "aisle": "2-18", "x": 78, "y": 22, "tags": ["tavuk", "fast food", "burger", "yemek"], "details": "Çıtır tavuk menüleri ve sandviç çeşitleri. Yemek katı ortak oturma alanına doğrudan erişim. Saatler: 10:00–22:00." },
    { "id": "m-205", "name": "Playland Oyun Alanı", "category": "kids", "zoneId": "z-f2-play", "floor": 2, "aisle": "2-24", "x": 20, "y": 45, "tags": ["oyun", "çocuk", "bowling", "eğlence"], "details": "Çocuk oyun parkı, bowling hatları ve simülatör oyunları. Saatler: 10:00–22:00." },
    { "id": "m-206", "name": "Starbucks Teras", "category": "cafe", "zoneId": "z-f2-terrace", "floor": 2, "aisle": "2-30", "x": 74, "y": 44, "tags": ["kahve", "kafe", "teras", "wi-fi"], "details": "Açık teraslı kahve ve atıştırmalık alanı. Çalışma masaları ve priz imkanı bulunur. Saatler: 10:00–22:30." },
    { "id": "m-207", "name": "Bebek Bakım & Mescit", "category": "reception", "zoneId": "z-f2-terrace", "floor": 2, "aisle": "2-34", "x": 90, "y": 46, "tags": ["bebek bakım", "emzirme", "mescit", "wc"], "details": "Alt değiştirme ünitesi, emzirme odası, bay/bayan mescit ve abdesthane alanı. Ziyaret saatleri boyunca ücretsiz açıktır." },
    { "id": "m-208", "name": "Merkez Asansör (2. Kat)", "category": "transition", "zoneId": "z-f2-elev", "floor": 2, "x": 46, "y": 28, "tags": ["asansör", "kat geçişi", "zemin", "1. kat"], "details": "Yemek ve Sinema katından 1. Kat, Zemin Kat ve otoparka iniş." },
    { "id": "m-209", "name": "Yürüyen Merdiven (2. Kat)", "category": "transition", "zoneId": "z-f2-stairs", "floor": 2, "x": 56, "y": 28, "tags": ["merdiven", "yürüyen merdiven", "kat geçişi"], "details": "2. Kattan 1. Kat ve Zemin Kata iniş." }
  ]
})json";

static const char VENUE_MUNICIPALITY_JSON[] PROGMEM = R"json({
  "schemaVersion": 1,
  "dataVersion": 1,
  "generatedAt": "2026-12-10T00:00:00Z",
  "venue": {
    "id": "municipality-001",
    "name": "Çanakkale Belediyesi",
    "type": "municipality",
    "floor": 0,
    "floors": 3,
    "size": { "width": 76, "depth": 48, "unit": "m" },
    "entrance": { "x": 38, "y": 0 },
    "checkout": { "x": 44, "y": 8 },
    "floorNames": ["Zemin Kat", "1. Kat", "2. Kat"],
    "quickFilters": [
      { "id": "qf-desk", "label": "Beyaz Masa", "category": "desk", "icon": "support_agent" },
      { "id": "qf-finance", "label": "Vezne", "category": "finance", "icon": "payments" },
      { "id": "qf-zoning", "label": "İmar", "category": "zoning", "icon": "architecture" },
      { "id": "qf-license", "label": "Ruhsat", "category": "license", "icon": "verified" },
      { "id": "qf-marriage", "label": "Nikah", "category": "marriage", "icon": "favorite" },
      { "id": "qf-social", "label": "Sosyal İşler", "category": "social", "icon": "volunteer_activism" }
    ],
    "categoryLabels": {
      "desk": "Beyaz Masa & Halkla İlişkiler",
      "finance": "Mali Hizmetler & Vezne",
      "marriage": "Evlendirme Dairesi",
      "police": "Zabıta & Güvenlik",
      "zoning": "İmar & Şehircilik",
      "license": "Ruhsat & Denetim",
      "records": "Yazı İşleri & Evrak",
      "infrastructure": "Fen İşleri & Altyapı",
      "management": "Başkanlık & Özel Kalem",
      "council": "Meclis & Komisyon",
      "social": "Kültür & Sosyal İşler",
      "legal": "Hukuk & Bilgi İşlem",
      "transition": "Kat Geçişi"
    },
    "terminology": {
      "item": "Müdürlük / Birim",
      "zone": "Kat Bölümü",
      "code": "Oda No"
    }
  },
  "zones": [
    { "id": "z-g-finance", "name": "Mali Hizmetler & Vezne", "kind": "finance", "floor": 0, "rect": { "x": 2, "y": 4, "w": 20, "h": 20 } },
    { "id": "z-g-desk", "name": "Ana Giriş & Beyaz Masa", "kind": "desk", "floor": 0, "rect": { "x": 26, "y": 4, "w": 24, "h": 12 } },
    { "id": "z-g-marriage", "name": "Evlendirme Dairesi", "kind": "marriage", "floor": 0, "rect": { "x": 54, "y": 4, "w": 20, "h": 20 } },
    { "id": "z-g-police", "name": "Zabıta & Güvenlik", "kind": "police", "floor": 0, "rect": { "x": 2, "y": 28, "w": 24, "h": 16 } },
    { "id": "z-g-wait", "name": "Bekleme Salonu & Kafeterya", "kind": "waiting", "floor": 0, "rect": { "x": 50, "y": 28, "w": 24, "h": 16 } },
    { "id": "z-g-elev", "name": "Merkez Asansör", "kind": "elevator", "floor": 0, "rect": { "x": 32, "y": 21, "w": 7, "h": 8 } },
    { "id": "z-g-stairs", "name": "Ana Merdiven", "kind": "stairs", "floor": 0, "rect": { "x": 41, "y": 21, "w": 6, "h": 8 } },

    { "id": "z-f1-zoning", "name": "İmar ve Şehircilik Müdürlüğü", "kind": "zoning", "floor": 1, "rect": { "x": 2, "y": 4, "w": 26, "h": 18 } },
    { "id": "z-f1-license", "name": "Ruhsat ve Denetim Müdürlüğü", "kind": "license", "floor": 1, "rect": { "x": 48, "y": 4, "w": 26, "h": 18 } },
    { "id": "z-f1-records", "name": "Yazı İşleri & Evrak Kayıt", "kind": "records", "floor": 1, "rect": { "x": 2, "y": 26, "w": 26, "h": 18 } },
    { "id": "z-f1-infra", "name": "Fen İşleri & Park Bahçeler", "kind": "infrastructure", "floor": 1, "rect": { "x": 48, "y": 26, "w": 26, "h": 18 } },
    { "id": "z-f1-elev", "name": "Merkez Asansör", "kind": "elevator", "floor": 1, "rect": { "x": 32, "y": 21, "w": 7, "h": 8 } },
    { "id": "z-f1-stairs", "name": "Ana Merdiven", "kind": "stairs", "floor": 1, "rect": { "x": 41, "y": 21, "w": 6, "h": 8 } },

    { "id": "z-f2-mgmt", "name": "Başkanlık Makamı & Özel Kalem", "kind": "management", "floor": 2, "rect": { "x": 2, "y": 4, "w": 26, "h": 18 } },
    { "id": "z-f2-council", "name": "Belediye Meclis Salonu", "kind": "council", "floor": 2, "rect": { "x": 48, "y": 4, "w": 26, "h": 18 } },
    { "id": "z-f2-social", "name": "Kültür & Sosyal İşler", "kind": "social", "floor": 2, "rect": { "x": 2, "y": 26, "w": 26, "h": 18 } },
    { "id": "z-f2-legal", "name": "Hukuk & Bilgi İşlem", "kind": "legal", "floor": 2, "rect": { "x": 48, "y": 26, "w": 26, "h": 18 } },
    { "id": "z-f2-elev", "name": "Merkez Asansör", "kind": "elevator", "floor": 2, "rect": { "x": 32, "y": 21, "w": 7, "h": 8 } },
    { "id": "z-f2-stairs", "name": "Ana Merdiven", "kind": "stairs", "floor": 2, "rect": { "x": 41, "y": 21, "w": 6, "h": 8 } }
  ],
  "pois": [
    { "id": "b-001", "name": "Beyaz Masa & Halkla İlişkiler", "category": "desk", "zoneId": "z-g-desk", "floor": 0, "aisle": "Z-01", "x": 38, "y": 10, "tags": ["beyaz masa", "danışma", "başvuru", "talep", "şikayet"], "details": "Hafta içi 08:30–17:00. Dilekçe kabul, talep/şikayet kaydı, sıra numarası alma ve birim yönlendirme hizmetleri." },
    { "id": "b-002", "name": "Emlak & Çevre Vergisi Veznesi", "category": "finance", "zoneId": "z-g-finance", "floor": 0, "aisle": "Z-04", "x": 10, "y": 10, "tags": ["vezne", "emlak vergisi", "çevre temizlik", "ödeme", "tahsilat"], "details": "Emlak vergisi, çevre temizlik vergisi ve ilan-reklam vergisi beyan ile tahsilat işlemleri. Nakit ve kredi kartı geçerlidir. 08:30–16:30." },
    { "id": "b-003", "name": "Harç & Borç Sorgulama Masası", "category": "finance", "zoneId": "z-g-finance", "floor": 0, "aisle": "Z-06", "x": 14, "y": 18, "tags": ["borç", "yapılandırma", "harç", "maliye", "vezne"], "details": "Sicil açma, vergi muafiyeti başvurusu, taksitlendirme ve borcu yoktur belgesi düzenleme. 08:30–17:00 (Öğle arası 12:30–13:30)." },
    { "id": "b-004", "name": "Evlendirme Memurluğu", "category": "marriage", "zoneId": "z-g-marriage", "floor": 0, "aisle": "Z-10", "x": 64, "y": 14, "tags": ["nikah", "evlendirme", "randevu", "evlilik"], "details": "Nikah başvurusu, gün alma ve evrak teslimi. Başvuru için kimlik kartı, sağlık raporu ve 4 adet vesikalık fotoğraf gereklidir. 08:30–16:30." },
    { "id": "b-005", "name": "Zabıta Başvuru Masası", "category": "police", "zoneId": "z-g-police", "floor": 0, "aisle": "Z-14", "x": 14, "y": 36, "tags": ["zabıta", "denetim", "şikayet", "pazar", "güvenlik"], "details": "Esnaf denetimi, çevre düzeni, gürültü ve pazar yeri başvuruları. Acil ihbarlar için 7/24 nöbetçi ekip görev başındadır." },
    { "id": "b-006", "name": "Engelli & Yaşlı Danışma Birimi", "category": "desk", "zoneId": "z-g-wait", "floor": 0, "aisle": "Z-18", "x": 62, "y": 36, "tags": ["engelli", "yaşlı", "erişilebilirlik", "refakat"], "details": "Öncelikli işlem desteği, işaret dili tercüman yönlendirmesi ve bina içi refakat hizmeti. Hafta içi 08:30–17:00." },
    { "id": "b-007", "name": "Merkez Asansör (Zemin)", "category": "transition", "zoneId": "z-g-elev", "floor": 0, "x": 35, "y": 25, "tags": ["asansör", "kat geçişi", "1. kat", "2. kat"], "details": "Zemin Kat, 1. Kat (İmar, Ruhsat, Fen İşleri) ve 2. Kat (Başkanlık, Meclis, Sosyal İşler) engelsiz erişim asansörü." },
    { "id": "b-008", "name": "Ana Merdiven (Zemin)", "category": "transition", "zoneId": "z-g-stairs", "floor": 0, "x": 44, "y": 25, "tags": ["merdiven", "kat geçişi"], "details": "Tüm katlara doğrudan erişim sağlayan ana hol merdiveni." },

    { "id": "b-101", "name": "İmar Durumu & Planlama Servisi", "category": "zoning", "zoneId": "z-f1-zoning", "floor": 1, "aisle": "101", "x": 10, "y": 10, "tags": ["imar", "parsel", "plan", "tapu"], "details": "İmar çapı, ada/parsel bilgisi, plan notları ve tevhid-ifraz başvuruları. Hafta içi 08:30–17:00 (Öğle arası 12:30–13:30)." },
    { "id": "b-102", "name": "Yapı Ruhsatı & İskan Birimi", "category": "zoning", "zoneId": "z-f1-zoning", "floor": 1, "aisle": "104", "x": 20, "y": 16, "tags": ["yapı ruhsatı", "iskan", "inşaat", "proje"], "details": "Mimari proje onayı, yapı kullanma izin belgesi (iskan) ve kat irtifakı işlemleri. Dosya teslim saatleri: 09:00–16:00." },
    { "id": "b-103", "name": "İşyeri Açma ve Çalışma Ruhsatı", "category": "license", "zoneId": "z-f1-license", "floor": 1, "aisle": "110", "x": 58, "y": 11, "tags": ["ruhsat", "işyeri", "esnaf", "denetim"], "details": "Sıhhi ve gayrisıhhi müessese işyeri açma ruhsatı, devir ve adres değişikliği başvuruları. 08:30–17:00." },
    { "id": "b-104", "name": "Numarataj & Adres Kayıt", "category": "license", "zoneId": "z-f1-license", "floor": 1, "aisle": "114", "x": 66, "y": 17, "tags": ["numarataj", "adres", "kapı numarası", "uavt"], "details": "UAVT adres kodu sorgulama, yeni bina kapı numarası tahsisi ve bağımsız bölüm tescili. 08:30–17:00." },
    { "id": "b-105", "name": "Yazı İşleri & Evrak Kayıt", "category": "records", "zoneId": "z-f1-records", "floor": 1, "aisle": "120", "x": 15, "y": 35, "tags": ["evrak", "dilekçe", "yazı işleri", "arşiv"], "details": "Resmi dilekçe teslimi, gelen-giden evrak takibi ve belediye arşiv belgeleri başvurusu. 08:30–17:00." },
    { "id": "b-106", "name": "Fen İşleri & Altyapı Talep", "category": "infrastructure", "zoneId": "z-f1-infra", "floor": 1, "aisle": "126", "x": 61, "y": 35, "tags": ["fen işleri", "asfalt", "kaldırım", "park", "altyapı"], "details": "Yol, kaldırım, asfalt, yağmur suyu hattı ve park bakım taleplerinin teknik inceleme ve planlama birimi. 08:30–17:00." },
    { "id": "b-107", "name": "Merkez Asansör (1. Kat)", "category": "transition", "zoneId": "z-f1-elev", "floor": 1, "x": 35, "y": 25, "tags": ["asansör", "kat geçişi", "zemin", "2. kat"], "details": "Zemin Kat (Beyaz Masa, Vezne, Nikah) ve 2. Kat (Başkanlık, Meclis, Sosyal İşler) bağlantısı." },
    { "id": "b-108", "name": "Ana Merdiven (1. Kat)", "category": "transition", "zoneId": "z-f1-stairs", "floor": 1, "x": 44, "y": 25, "tags": ["merdiven", "kat geçişi"], "details": "1. Kattan Zemin ve 2. Kata yaya geçişi." },

    { "id": "b-201", "name": "Başkanlık Özel Kalem", "category": "management", "zoneId": "z-f2-mgmt", "floor": 2, "aisle": "201", "x": 15, "y": 13, "tags": ["başkanlık", "özel kalem", "randevu", "makam"], "details": "Belediye Başkanı ve Başkan Yardımcıları randevu talepleri, protokol ve resmi davet işlemleri. 08:30–17:00." },
    { "id": "b-202", "name": "Belediye Meclis Salonu", "category": "council", "zoneId": "z-f2-council", "floor": 2, "aisle": "205", "x": 61, "y": 13, "tags": ["meclis", "toplantı", "komisyon", "karar"], "details": "Aylık olağan Belediye Meclis toplantıları her ayın ilk haftası halka açık olarak burada gerçekleştirilir." },
    { "id": "b-203", "name": "Kültür & Sosyal İşler Müdürlüğü", "category": "social", "zoneId": "z-f2-social", "floor": 2, "aisle": "210", "x": 10, "y": 33, "tags": ["kültür", "kurs", "etkinlik", "sanat", "spor"], "details": "Meslek edindirme kursları, kültür merkezi etkinlikleri, gençlik ve spor kulübü kayıt işlemleri. 08:30–17:00." },
    { "id": "b-204", "name": "Sosyal Yardım Başvuru Birimi", "category": "social", "zoneId": "z-f2-social", "floor": 2, "aisle": "212", "x": 20, "y": 39, "tags": ["sosyal yardım", "destek", "burs", "gıda", "aile"], "details": "Sosyal destek kartı, eğitim yardımı, evde bakım ve sıcak yemek başvuruları. Kimlik kartı ile şahsen başvuru yapılır." },
    { "id": "b-205", "name": "Hukuk İşleri Müdürlüğü", "category": "legal", "zoneId": "z-f2-legal", "floor": 2, "aisle": "218", "x": 56, "y": 34, "tags": ["hukuk", "avukat", "icra", "uzlaşma"], "details": "Belediye hukuk danışmanlığı, tebligat ve icra dosyası bilgilendirme birimi. 08:30–17:00." },
    { "id": "b-206", "name": "E-Belediye & Bilgi İşlem Destek", "category": "legal", "zoneId": "z-f2-legal", "floor": 2, "aisle": "221", "x": 66, "y": 39, "tags": ["e-belediye", "e-devlet", "bilgi işlem", "online"], "details": "e-Belediye üyelik doğrulama, online ödeme desteği ve dijital başvuru teknik yardım masası." },
    { "id": "b-207", "name": "Merkez Asansör (2. Kat)", "category": "transition", "zoneId": "z-f2-elev", "floor": 2, "x": 35, "y": 25, "tags": ["asansör", "kat geçişi", "zemin", "1. kat"], "details": "2. Kattan 1. Kat ve Zemin Kata iniş." },
    { "id": "b-208", "name": "Ana Merdiven (2. Kat)", "category": "transition", "zoneId": "z-f2-stairs", "floor": 2, "x": 44, "y": 25, "tags": ["merdiven", "kat geçişi"], "details": "2. Kattan 1. Kat ve Zemin Kata yaya inişi." }
  ]
})json";

static const char VENUE_WAREHOUSE_JSON[] PROGMEM = R"json({
  "schemaVersion": 1,
  "dataVersion": 1,
  "generatedAt": "2026-12-23T00:00:00Z",
  "venue": {
    "id": "warehouse-001",
    "name": "Çanakkale Deneyap Depo",
    "type": "warehouse",
    "floor": 0,
    "floors": 1,
    "size": { "width": 50, "depth": 28, "unit": "m" },
    "entrance": { "x": 2, "y": 10.3 },
    "checkout": { "x": 42, "y": 3.25 },
    "floorNames": ["Zemin Kat"],
    "quickFilters": [
      { "id": "qf-mcu", "label": "Kartlar", "category": "microcontroller", "icon": "memory" },
      { "id": "qf-sensor", "label": "Sensör", "category": "sensor", "icon": "sensors" },
      { "id": "qf-motor", "label": "Motor", "category": "actuator", "icon": "precision_manufacturing" },
      { "id": "qf-mech", "label": "Mekanik", "category": "mechanical", "icon": "handyman" },
      { "id": "qf-power", "label": "Güç & Pil", "category": "power", "icon": "battery_charging_full" },
      { "id": "qf-tools", "label": "El Aleti", "category": "tools", "icon": "build" },
      { "id": "qf-3d", "label": "3B Baskı", "category": "printing3d", "icon": "view_in_ar" },
      { "id": "qf-dispatch", "label": "Teslimat", "category": "dispatch", "icon": "inventory_2" }
    ],
    "categoryLabels": {
      "microcontroller": "Mikrodenetleyici & Kart",
      "sensor": "Sensör & Ekran",
      "actuator": "Motor & Sürücü",
      "mechanical": "Mekanik & Şasi",
      "power": "Güç, Pil & Kablo",
      "tools": "El Aleti & Ölçüm",
      "printing3d": "3B Yazıcı & Filament",
      "dispatch": "Envanter & Teslimat"
    },
    "terminology": {
      "item": "Malzeme / Ekipman",
      "zone": "Raf / Alan",
      "code": "Raf Kodu"
    }
  },
  "zones": [
    { "id": "z-sol-raf", "name": "Raf A • Kablo & Sarf", "kind": "aisle", "floor": 0, "rect": { "x": 1, "y": 16, "w": 4, "h": 11 } },
    { "id": "z-ust-1", "name": "Raf B • Deneyap & ESP32", "kind": "aisle", "floor": 0, "rect": { "x": 6, "y": 22, "w": 10, "h": 5 } },
    { "id": "z-ust-2", "name": "Raf C • Sensör & Ekran", "kind": "aisle", "floor": 0, "rect": { "x": 17, "y": 22, "w": 10, "h": 5 } },
    { "id": "z-ust-3", "name": "Raf D • Güç & Batarya", "kind": "aisle", "floor": 0, "rect": { "x": 28, "y": 22, "w": 10, "h": 5 } },
    { "id": "z-ust-4", "name": "Raf E • 3B Baskı & Filament", "kind": "aisle", "floor": 0, "rect": { "x": 39, "y": 22, "w": 10, "h": 5 } },

    { "id": "z-orta-1", "name": "Raf F • Motor & Sürücü", "kind": "aisle", "floor": 0, "rect": { "x": 13, "y": 6, "w": 5, "h": 12 } },
    { "id": "z-orta-2", "name": "Raf G • Mekanik & Şasi", "kind": "aisle", "floor": 0, "rect": { "x": 18.5, "y": 6, "w": 5, "h": 12 } },

    { "id": "z-alt-1", "name": "Raf H • El Aletleri", "kind": "aisle", "floor": 0, "rect": { "x": 2.5, "y": 1, "w": 10.5, "h": 4.5 } },
    { "id": "z-alt-2", "name": "Raf I • Ölçüm & Bakım", "kind": "aisle", "floor": 0, "rect": { "x": 24, "y": 1, "w": 11, "h": 4.5 } },
    { "id": "z-alt-3", "name": "Envanter & Teslimat Masası", "kind": "checkout", "floor": 0, "rect": { "x": 36.5, "y": 1, "w": 11, "h": 4.5 } }
  ],
  "pois": [
    { "id": "d-001", "name": "Jumper Kablo, Direnç & LED Kutusu", "category": "power", "zoneId": "z-sol-raf", "floor": 0, "aisle": "A-01", "x": 3, "y": 24, "tags": ["jumper", "kablo", "direnç", "kondansatör", "led", "komponent"], "details": "Erkek-erkek, dişi-erkek, dişi-dişi jumper kablolar, 220Ω–100kΩ direnç çekmeceleri ve LED setleri." },
    { "id": "d-002", "name": "Makaron, Lehim & Bağlantı Sarfları", "category": "power", "zoneId": "z-sol-raf", "floor": 0, "aisle": "A-02", "x": 3, "y": 19, "tags": ["makaron", "header", "klemens", "usb kablo", "sarf"], "details": "Isıyla daralan makaron, erkek/dişi pin header, klemens, JST konnektör ve USB-C veri kabloları." },

    { "id": "d-003", "name": "Deneyap Kart & ESP32 Setleri", "category": "microcontroller", "zoneId": "z-ust-1", "floor": 0, "aisle": "B-01", "x": 9, "y": 24.5, "tags": ["deneyap kart", "esp32", "wi-fi", "bluetooth", "mikrodenetleyici"], "details": "Deneyap Kart 1A, Deneyap Mini, ESP32 DevKit V1 geliştirme kartları. Antistatik kutularda adetli stoklanır." },
    { "id": "d-004", "name": "Arduino Uno / Nano & Breadboard", "category": "microcontroller", "zoneId": "z-ust-1", "floor": 0, "aisle": "B-02", "x": 13.5, "y": 24.5, "tags": ["arduino", "uno", "nano", "breadboard", "prototip"], "details": "830 pin ve 400 pin breadboard, Arduino Uno R3, Nano kartları ve başlangıç prototipleme kitleri." },

    { "id": "d-005", "name": "Mesafe, IMU & Sıcaklık Sensörleri", "category": "sensor", "zoneId": "z-ust-2", "floor": 0, "aisle": "C-01", "x": 20, "y": 24.5, "tags": ["sensör", "hc-sr04", "imu", "mpu6050", "dht22", "ultrasonik"], "details": "HC-SR04 ultrasonik mesafe, MPU6050 ivmeölçer, DHT22/BME280 sıcaklık-nem, çizgi ve gaz sensör modülleri." },
    { "id": "d-006", "name": "I2C 2x16 LCD & OLED Ekranlar", "category": "sensor", "zoneId": "z-ust-2", "floor": 0, "aisle": "C-02", "x": 24.5, "y": 24.5, "tags": ["lcd", "i2c", "oled", "ekran", "buton", "buzzer"], "details": "PCF8574 I2C 2x16 karakter LCD, 0.96 inç SSD1306 OLED ekranlar, taktik butonlar ve aktif/pasif buzzer setleri." },

    { "id": "d-007", "name": "18650 Li-Ion & 3S LiPo Bataryalar", "category": "power", "zoneId": "z-ust-3", "floor": 0, "aisle": "D-01", "x": 31, "y": 24.5, "tags": ["pil", "batarya", "lipo", "18650", "şarj", "bms"], "details": "Yangına dayanıklı LiPo çantasında 2S/3S bataryalar, 18650 pil yuvaları, TP4056 ve dengeli şarj cihazları." },
    { "id": "d-008", "name": "5V / 12V Adaptör & Buck-Boost", "category": "power", "zoneId": "z-ust-3", "floor": 0, "aisle": "D-02", "x": 35.5, "y": 24.5, "tags": ["adaptör", "güç kaynağı", "lm2596", "regülatör", "voltaj"], "details": "5V 3A / 12V 5A güç adaptörleri, LM2596 voltaj düşürücü (buck), MT3608 yükseltici ve masa güç kaynakları." },

    { "id": "d-009", "name": "PLA / PETG Filament Makaraları", "category": "printing3d", "zoneId": "z-ust-4", "floor": 0, "aisle": "E-01", "x": 42, "y": 24.5, "tags": ["filament", "pla", "petg", "tpu", "3b yazıcı", "baskı"], "details": "Nem kontrollü dolapta 1.75 mm PLA, PETG ve esnek TPU filament makaraları (siyah, beyaz, kırmızı, mavi, gri)." },
    { "id": "d-010", "name": "Nozzle, Tabla & 3B Yazıcı Yedekleri", "category": "printing3d", "zoneId": "z-ust-4", "floor": 0, "aisle": "E-02", "x": 46.5, "y": 24.5, "tags": ["nozzle", "hotend", "pei tabla", "spatula", "yedek parça"], "details": "0.4 mm / 0.6 mm pirinç nozzle setleri, manyetik PEI baskı tablaları, PTFE boru, spatula ve temizlik iğneleri." },

    { "id": "d-011", "name": "SG90 & MG996R Servo Motorlar", "category": "actuator", "zoneId": "z-orta-1", "floor": 0, "aisle": "F-01", "x": 15.5, "y": 15, "tags": ["servo", "sg90", "mg996r", "robot kol", "motor"], "details": "Mikro plastik dişli SG90 ve yüksek torklu metal dişli MG996R servo motorlar ile servo başlık aksesuarları." },
    { "id": "d-012", "name": "Redüktörlü DC & Step Motorlar", "category": "actuator", "zoneId": "z-orta-1", "floor": 0, "aisle": "F-02", "x": 15.5, "y": 11.5, "tags": ["dc motor", "step motor", "nema17", "redüktör", "enkoder"], "details": "6V/12V sarı redüktörlü DC motorlar, N20 mikro metal motorlar ve NEMA 17 step motor stok rafı." },
    { "id": "d-013", "name": "L298N & TB6612 Motor Sürücüler", "category": "actuator", "zoneId": "z-orta-1", "floor": 0, "aisle": "F-03", "x": 15.5, "y": 8.5, "tags": ["sürücü", "l298n", "tb6612", "a4988", "röle"], "details": "Çift kanallı L298N, TB6612FNG DC motor sürücü kartları, A4988 step sürücüler ve 5V röle modülleri." },

    { "id": "d-014", "name": "Robot Şasi & Tekerlek Kitleri", "category": "mechanical", "zoneId": "z-orta-2", "floor": 0, "aisle": "G-01", "x": 21, "y": 14.5, "tags": ["şasi", "tekerlek", "sarhoş teker", "pleksi", "mekanik"], "details": "2WD/4WD pleksi ve alüminyum robot şasileri, silikon tekerlekler, sarhoş tekerlek ve motor braketleri." },
    { "id": "d-015", "name": "M3/M4 Vida, Somun & Rulman Kutusu", "category": "mechanical", "zoneId": "z-orta-2", "floor": 0, "aisle": "G-02", "x": 21, "y": 9.5, "tags": ["vida", "somun", "rulman", "aralayıcı", "standoff"], "details": "M2/M3/M4 imbus vida-somun kutuları, pirinç/naylon aralayıcılar (standoff), rulman ve kayış-kasnak setleri." },

    { "id": "d-016", "name": "Havya İstasyonu & Lehim Takımı", "category": "tools", "zoneId": "z-alt-1", "floor": 0, "aisle": "H-01", "x": 5.5, "y": 3.25, "tags": ["havya", "lehim", "pasta", "pompa", "büyüteç"], "details": "Isı ayarlı havya istasyonları, kurşunsuz lehim teli, lehim pompası ve üçüncü el büyüteç standı." },
    { "id": "d-017", "name": "Pense, Yan Keski & Tornavida Seti", "category": "tools", "zoneId": "z-alt-1", "floor": 0, "aisle": "H-02", "x": 10, "y": 3.25, "tags": ["pense", "yan keski", "tornavida", "kablo soyucu", "el aleti"], "details": "Elektronikçi yan keski, kargaburun, kablo soyucu, alyan anahtar ve hassas tornavida takımları." },

    { "id": "d-018", "name": "Dijital Multimetre & Osiloskop", "category": "tools", "zoneId": "z-alt-2", "floor": 0, "aisle": "I-01", "x": 27.5, "y": 3.25, "tags": ["multimetre", "ölçü aleti", "osiloskop", "mantık analizörü"], "details": "Otomatik kademeli dijital multimetreler, mantık analizörü ve taşınabilir cep osiloskopları." },
    { "id": "d-019", "name": "Sıcak Silikon, Kumpas & Bakım Kiti", "category": "tools", "zoneId": "z-alt-2", "floor": 0, "aisle": "I-02", "x": 32, "y": 3.25, "tags": ["silikon tabancası", "kumpas", "bant", "bakım"], "details": "Sıcak silikon tabancaları, dijital kumpas, izole bant, çift taraflı bant ve kontakt sprey bakım kiti." },

    { "id": "d-020", "name": "Malzeme Teslim & Zimmet Masası", "category": "dispatch", "zoneId": "z-alt-3", "floor": 0, "aisle": "T-01", "x": 42, "y": 3.25, "tags": ["teslimat", "zimmet", "envanter", "kayıt", "iade", "barkod"], "details": "Atölye proje ekipleri için malzeme çıkış, zimmet kaydı, iade kontrolü ve eksik stok bildirim noktası." }
  ]
})json";

static constexpr DemoVenueScene DEMO_SCENES[] = {
    {"hospital",     "Sehir Hastane",  "HST", VENUE_HOSPITAL_JSON,     VENUE_HOSPITAL_EN_JSON},
    {"mall",         "17-Surda AVM",   "AVM", VENUE_MALL_JSON,         VENUE_MALL_EN_JSON},
    {"municipality", "Canakkale Bel.", "BLD", VENUE_MUNICIPALITY_JSON, VENUE_MUNICIPALITY_EN_JSON},
    {"warehouse",    "Deneyap Depo",   "DPO", VENUE_WAREHOUSE_JSON,    VENUE_WAREHOUSE_EN_JSON},
};

static constexpr uint8_t DEMO_SCENE_COUNT =
    static_cast<uint8_t>(sizeof(DEMO_SCENES) / sizeof(DEMO_SCENES[0]));

static const char NOT_FOUND_JSON[] PROGMEM = R"json({"error":"not_found","message":"Bilinmeyen uç nokta"})json";

static const char DEBUG_HTML[] PROGMEM = R"html(<!DOCTYPE html>
<html lang="tr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Deneyap Mekan Sunucusu</title>
<style>
  body { font-family: system-ui, sans-serif; margin: 0; padding: 24px; background: #f5f7fa; color: #1f2933; }
  h1 { font-size: 22px; margin: 0 0 4px; }
  p.sub { margin: 0 0 20px; color: #616e7c; font-size: 14px; }
  .card { background: #fff; border: 1px solid #e1e7ed; border-radius: 10px; padding: 16px; max-width: 640px; }
  ul { margin: 0; padding-left: 18px; }
  li { margin: 10px 0; }
  code { background: #eef2f6; padding: 2px 6px; border-radius: 4px; font-size: 13px; }
  a { color: #2563eb; text-decoration: none; }
  a:hover { text-decoration: underline; }
</style>
</head>
<body>
  <h1>Deneyap Mekan Sunucusu</h1>
  <p class="sub">Yerel mekan verisi sunucusu (protokol v1 &mdash; LCD uzerinden mekan secilebilir)</p>
  <div class="card">
    <ul>
      <li><a href="/api/v1/venue.json">/api/v1/venue.json</a> &mdash; aktif mekan, katlar, bölümler ve POI'ler (GET / POST / PUT / DELETE)</li>
      <li><a href="/api/v1/health">/api/v1/health</a> &mdash; sunucu, aktif sahne ve düzenleme modu durumu</li>
      <li><code>POST /api/v1/edit-mode</code> &mdash; özel istek kodu (<code>X-Edit-Code</code>) ile düzenleme moduna giriş</li>
      <li><code>DELETE /api/v1/edit-mode</code> &mdash; düzenleme modunu iptal etme</li>
      <li><code>POST /api/v1/reset</code> &mdash; aktif mekanın varsayılan demo verisine sıfırlama</li>
    </ul>
  </div>
</body>
</html>)html";

#endif  // VENUE_DATA_H
