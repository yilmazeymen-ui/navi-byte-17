# Reyon (Aisle) Sistemi Kullanım Kılavuzu

Bu doküman, ESP32 yerel mekan sunucusunun (`/api/v1/venue.json`) döndürdüğü `zones[]` ve `pois[]` listelerindeki **`aisle`** (reyon) alanının raf bazlı yapısını ve nasıl kullanılacağını açıklar.

## 1. Raf ve Konum Mantığı

Reyon kodu iki parçadan oluşur: **Harf (raf)** + **Sayı (raf içi konum)**.

### Harf — Rafın Göreli Konumu
Tüm mekanı sabit bir ızgaraya bölmek yerine yalnızca `kind: "aisle"` olan raflar kendi aralarındaki konuma göre sıralanır. İki raf arasında boşluk (koridor) olsa bile harfler **boşluksuz** artar:

1. Raflar soldan sağa (`rect.x`), aynı X hizasında ise aşağıdan yukarıya (`rect.y`) sıralanır.
2. Sıraya göre `A`, `B`, `C`, ... harfleri atanır ve her rafın `zones[]` nesnesinde `"aisle": "A"` şeklinde yer alır.

| Raf (`zone.id`) | İsim | `rect (x, y, w, h)` | Raf Harfi (`aisle`) |
| --- | --- | --- | --- |
| `z-fruit` | Manav | `(2, 6, 9, 14)` | `A` |
| `z-cleaning` | Temizlik | `(2, 24, 9, 12)` | `B` |
| `z-dairy` | Süt Ürünleri | `(13, 6, 9, 14)` | `C` |
| `z-drinks` | İçecek | `(13, 24, 9, 12)` | `D` |
| `z-meat` | Et ve Şarküteri | `(24, 6, 9, 14)` | `E` |
| `z-bakery` | Fırın | `(35, 5, 7, 10)` | `F` |

> Not: `z-checkout` (`kind: "checkout"`) raf olmadığı için harf almaz.

### Sayı — Raf İçindeki Konum
Sayı, ürünün tüm haritadaki Y koordinatını değil, **kendi rafı içindeki** aşağıdan yukarıya konumunu belirtir (`2 m` dilimler halinde):

$$\text{Sayı} = \lfloor (poi.y - zone.rect.y) / 2 \rfloor + 1$$

- Rafın en alt `0 .. 2 m` bölümü → `1`
- `2 .. 4 m` bölümü → `2`
- `4 .. 6 m` bölümü → `3`
- ...

Örneğin `z-dairy` (`aisle: "C"`, `rect.y = 6`) rafındaki **Süt** (`y = 8`):
- Harf: `C`
- Sayı: `floor((8 - 6) / 2) + 1 = 2`
- Sonuç: **`C2`**

## 2. API Yanıtı Yapısı

`GET /api/v1/venue.json` (veya `/api/v1/venue`) uç noktasından dönen ilgili alanlar:

```json
{
  "zones": [
    { "id": "z-dairy", "name": "Süt Ürünleri", "kind": "aisle", "aisle": "C", "rect": { "x": 13, "y": 6, "w": 9, "h": 14 } }
  ],
  "pois": [
    { "id": "p-001", "name": "Süt", "category": "dairy", "zoneId": "z-dairy", "nodeId": "n-aisle-dairy", "aisle": "C2", "x": 14.5, "y": 8, "tags": ["süt", "süt ürünleri"] }
  ]
}
```

## 3. Mevcut Ürünlerin Reyon Listesi

| ID | Ürün | Raf (`zoneId`) | Konum `(x, y)` | Reyon (`aisle`) |
| --- | --- | --- | --- | --- |
| `p-004` | Elma | `z-fruit` (`A`) | `(4, 8)` | `A2` |
| `p-005` | Muz | `z-fruit` (`A`) | `(6, 10)` | `A3` |
| `p-006` | Domates | `z-fruit` (`A`) | `(8, 12)` | `A4` |
| `p-010` | Deterjan | `z-cleaning` (`B`) | `(4, 26)` | `B2` |
| `p-001` | Süt | `z-dairy` (`C`) | `(14.5, 8)` | `C2` |
| `p-002` | Yoğurt | `z-dairy` (`C`) | `(16.5, 10)` | `C3` |
| `p-003` | Peynir | `z-dairy` (`C`) | `(18.5, 12)` | `C4` |
| `p-011` | Su | `z-drinks` (`D`) | `(15, 26)` | `D2` |
| `p-012` | Kola | `z-drinks` (`D`) | `(17, 28)` | `D3` |
| `p-007` | Tavuk | `z-meat` (`E`) | `(26, 8)` | `E2` |
| `p-008` | Kıyma | `z-meat` (`E`) | `(28, 10)` | `E3` |
| `p-009` | Ekmek | `z-bakery` (`F`) | `(37, 7)` | `F2` |

## 4. Mobil Uygulamada (Flutter / Dart) Kullanım

`Zone` ve `Poi` modellerinize `aisle` alanını ekleyerek JSON'dan doğrudan okuyabilirsiniz:

```dart
class Poi {
  final String id;
  final String name;
  final String zoneId;
  final String aisle;
  final double x;
  final double y;

  Poi({
    required this.id,
    required this.name,
    required this.zoneId,
    required this.aisle,
    required this.x,
    required this.y,
  });

  factory Poi.fromJson(Map<String, dynamic> json) {
    return Poi(
      id: json['id'] as String,
      name: json['name'] as String,
      zoneId: json['zoneId'] as String,
      aisle: json['aisle'] as String? ?? '',
      x: (json['x'] as num).toDouble(),
      y: (json['y'] as num).toDouble(),
    );
  }
}
```

### Dinamik Hesaplama

Yeni bir raf veya ürün eklendiğinde aynı kural şu şekilde uygulanabilir:

```dart
Map<String, String> assignShelfLetters(List<Zone> zones) {
  final shelves = zones.where((z) => z.kind == 'aisle').toList()
    ..sort((a, b) {
      final cmpX = a.rect.x.compareTo(b.rect.x);
      return cmpX != 0 ? cmpX : a.rect.y.compareTo(b.rect.y);
    });

  return {
    for (var i = 0; i < shelves.length; i++)
      shelves[i].id: String.fromCharCode('A'.codeUnitAt(0) + i),
  };
}

String calculatePoiAisle(double poiY, Zone shelf, String shelfLetter, {double stepMeters = 2.0}) {
  final index = ((poiY - shelf.rect.y) / stepMeters).floor() + 1;
  return '$shelfLetter$index';
}
```
