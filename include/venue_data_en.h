#ifndef VENUE_DATA_EN_H
#define VENUE_DATA_EN_H

#include <Arduino.h>

// ---------------------------------------------------------------------------
// English venue packets (PROGMEM) matching the 4 demo scenes in venue_data.h
//   0: hospital     -> City Hospital
//   1: mall         -> 17-Surda Mall
//   2: municipality -> Canakkale Municipality
//   3: warehouse    -> Canakkale Deneyap Warehouse
// ---------------------------------------------------------------------------

static const char VENUE_HOSPITAL_EN_JSON[] PROGMEM = R"json({
  "schemaVersion": 1,
  "dataVersion": 1,
  "generatedAt": "2026-12-23T00:00:00Z",
  "venue": {
    "id": "hospital-001",
    "name": "City Hospital",
    "type": "hospital",
    "floor": 0,
    "floors": 3,
    "size": { "width": 80, "depth": 50, "unit": "m" },
    "entrance": { "x": 40, "y": 0 },
    "checkout": { "x": 45, "y": 8 },
    "floorNames": ["Ground Floor", "1st Floor", "2nd Floor"],
    "quickFilters": [
      { "id": "qf-emerg", "label": "Emergency", "category": "emergency", "icon": "local_hospital" },
      { "id": "qf-pharm", "label": "Pharmacy", "category": "pharmacy", "icon": "local_pharmacy" },
      { "id": "qf-info", "label": "Info Desk", "category": "reception", "icon": "info" },
      { "id": "qf-poly", "label": "Polyclinic", "category": "polyclinic", "icon": "medical_services" },
      { "id": "qf-lab", "label": "Laboratory", "category": "lab", "icon": "science" },
      { "id": "qf-rad", "label": "Radiology", "category": "radiology", "icon": "biotech" }
    ],
    "categoryLabels": {
      "emergency": "Emergency Room",
      "polyclinic": "Polyclinics",
      "radiology": "Radiology",
      "lab": "Laboratory",
      "pharmacy": "Pharmacy",
      "reception": "Information & Admission",
      "transition": "Floor Access",
      "inpatient": "Inpatient & Wards",
      "surgery": "Surgery & Operating Rooms"
    },
    "terminology": {
      "item": "Unit / Room",
      "zone": "Department",
      "code": "Room No"
    }
  },
  "quickFilters": [
    { "id": "qf-emerg", "label": "Emergency", "category": "emergency", "icon": "local_hospital" },
    { "id": "qf-pharm", "label": "Pharmacy", "category": "pharmacy", "icon": "local_pharmacy" },
    { "id": "qf-info", "label": "Info Desk", "category": "reception", "icon": "info" },
    { "id": "qf-poly", "label": "Polyclinic", "category": "polyclinic", "icon": "medical_services" },
    { "id": "qf-lab", "label": "Laboratory", "category": "lab", "icon": "science" },
    { "id": "qf-rad", "label": "Radiology", "category": "radiology", "icon": "biotech" }
  ],
  "categories": [
    { "id": "emergency", "name": "Emergency Room", "color": "#E53935", "icon": "local_hospital" },
    { "id": "polyclinic", "name": "Polyclinics", "color": "#1E88E5", "icon": "medical_services" },
    { "id": "pharmacy", "name": "Pharmacy", "color": "#43A047", "icon": "local_pharmacy" },
    { "id": "radiology", "name": "Radiology", "color": "#8E24AA", "icon": "biotech" },
    { "id": "lab", "name": "Laboratory", "color": "#00ACC1", "icon": "science" },
    { "id": "reception", "name": "Information & Admission", "color": "#FB8C00", "icon": "info" },
    { "id": "transition", "name": "Floor Access", "color": "#546E7A", "icon": "stairs" },
    { "id": "inpatient", "name": "Inpatient & Wards", "color": "#3949AB", "icon": "hotel" },
    { "id": "surgery", "name": "Surgery & Operating Rooms", "color": "#D81B60", "icon": "health_and_safety" }
  ],
  "zones": [
    { "id": "z-g-emerg", "name": "Emergency Room", "kind": "emergency", "floor": 0, "rect": { "x": 2, "y": 4, "w": 22, "h": 20 } },
    { "id": "z-g-rec", "name": "Main Entrance & Info", "kind": "reception", "floor": 0, "rect": { "x": 30, "y": 4, "w": 20, "h": 12 } },
    { "id": "z-g-pharm", "name": "Pharmacy", "kind": "pharmacy", "floor": 0, "rect": { "x": 56, "y": 4, "w": 20, "h": 12 } },
    { "id": "z-g-rad", "name": "Radiology Wing", "kind": "radiology", "floor": 0, "rect": { "x": 2, "y": 28, "w": 26, "h": 18 } },
    { "id": "z-g-cafe", "name": "Cafeteria", "kind": "cafe", "floor": 0, "rect": { "x": 56, "y": 28, "w": 20, "h": 18 } },
    { "id": "z-g-elev", "name": "Central Elevator", "kind": "elevator", "floor": 0, "rect": { "x": 36, "y": 22, "w": 8, "h": 8 } },
    { "id": "z-g-stairs", "name": "East Stairs", "kind": "stairs", "floor": 0, "rect": { "x": 46, "y": 22, "w": 6, "h": 8 } },

    { "id": "z-f1-poly-w", "name": "West Polyclinics", "kind": "polyclinic", "floor": 1, "rect": { "x": 2, "y": 4, "w": 26, "h": 20 } },
    { "id": "z-f1-poly-e", "name": "East Polyclinics", "kind": "polyclinic", "floor": 1, "rect": { "x": 52, "y": 4, "w": 26, "h": 20 } },
    { "id": "z-f1-lab", "name": "Central Laboratory", "kind": "lab", "floor": 1, "rect": { "x": 2, "y": 28, "w": 26, "h": 18 } },
    { "id": "z-f1-wait", "name": "Waiting Lounge", "kind": "waiting", "floor": 1, "rect": { "x": 52, "y": 28, "w": 26, "h": 18 } },
    { "id": "z-f1-elev", "name": "Central Elevator", "kind": "elevator", "floor": 1, "rect": { "x": 36, "y": 22, "w": 8, "h": 8 } },
    { "id": "z-f1-stairs", "name": "East Stairs", "kind": "stairs", "floor": 1, "rect": { "x": 46, "y": 22, "w": 6, "h": 8 } },

    { "id": "z-f2-surg", "name": "Surgery & Operating Rooms", "kind": "surgery", "floor": 2, "rect": { "x": 2, "y": 4, "w": 28, "h": 22 } },
    { "id": "z-f2-icu", "name": "Intensive Care Unit", "kind": "icu", "floor": 2, "rect": { "x": 50, "y": 4, "w": 28, "h": 22 } },
    { "id": "z-f2-inpat", "name": "Inpatient Ward", "kind": "inpatient", "floor": 2, "rect": { "x": 2, "y": 28, "w": 30, "h": 18 } },
    { "id": "z-f2-doc", "name": "Doctors & Nurses Station", "kind": "staff", "floor": 2, "rect": { "x": 48, "y": 28, "w": 30, "h": 18 } },
    { "id": "z-f2-elev", "name": "Central Elevator", "kind": "elevator", "floor": 2, "rect": { "x": 36, "y": 22, "w": 8, "h": 8 } },
    { "id": "z-f2-stairs", "name": "East Stairs", "kind": "stairs", "floor": 2, "rect": { "x": 46, "y": 22, "w": 6, "h": 8 } }
  ],
  "pois": [
    { "id": "p-001", "name": "Emergency Triage", "category": "emergency", "zoneId": "z-g-emerg", "floor": 0, "x": 8, "y": 10, "tags": ["emergency", "triage", "urgent", "red zone"], "details": "Open 24/7 for initial assessment. Patients are prioritized into red, yellow, and green care zones." },
    { "id": "p-002", "name": "Emergency Treatment Room", "category": "emergency", "zoneId": "z-g-emerg", "floor": 0, "x": 16, "y": 14, "tags": ["emergency", "trauma", "treatment"], "details": "Trauma care, wound dressing, injections, and urgent stabilization supervised 24/7 by on-call emergency physicians." },
    { "id": "p-003", "name": "Patient Admission & Info", "category": "reception", "zoneId": "z-g-rec", "floor": 0, "x": 40, "y": 8, "tags": ["info", "admission", "registration", "desk"], "details": "Appointment verification, clinic registration, insurance check-in, and visitor guidance. Hours: 07:30–17:00." },
    { "id": "p-004", "name": "Hospital Pharmacy", "category": "pharmacy", "zoneId": "z-g-pharm", "floor": 0, "x": 64, "y": 8, "tags": ["pharmacy", "medicine", "prescription"], "details": "Lead Pharmacist Selin Kaya. Inpatient medication supply, e-prescription counseling, and medical consumables. Hours: 08:00–18:00." },
    { "id": "p-005", "name": "X-Ray Imaging", "category": "radiology", "zoneId": "z-g-rad", "floor": 0, "x": 8, "y": 34, "tags": ["x-ray", "radiology", "imaging"], "details": "Digital chest, bone, and joint radiography. Remove metal accessories beforehand and inform the technician if pregnant." },
    { "id": "p-006", "name": "MRI Scanner", "category": "radiology", "zoneId": "z-g-rad", "floor": 0, "x": 20, "y": 38, "tags": ["mri", "scan", "radiology"], "details": "1.5 Tesla closed MRI unit. Arrive 15 minutes early; notify staff of any pacemaker or metal implants." },
    { "id": "p-007", "name": "Central Elevator (Ground)", "category": "transition", "zoneId": "z-g-elev", "floor": 0, "x": 40, "y": 26, "tags": ["elevator", "lift", "1st floor", "2nd floor"], "details": "Wheelchair- and stretcher-accessible main elevator connecting Ground, 1st, and 2nd floors." },
    { "id": "p-008", "name": "East Stairs (Ground)", "category": "transition", "zoneId": "z-g-stairs", "floor": 0, "x": 49, "y": 26, "tags": ["stairs", "floor access", "exit"], "details": "Direct east wing stairwell serving all floors and emergency exit route." },

    { "id": "p-101", "name": "Internal Medicine Clinic", "category": "polyclinic", "zoneId": "z-f1-poly-w", "floor": 1, "x": 8, "y": 10, "tags": ["internal medicine", "checkup", "clinic"], "details": "Dr. Ahmet Yilmaz • Weekdays 08:30–16:30. General internal medicine, diabetes, hypertension, and chronic disease follow-up." },
    { "id": "p-102", "name": "Cardiology Clinic", "category": "polyclinic", "zoneId": "z-f1-poly-w", "floor": 1, "x": 18, "y": 12, "tags": ["cardiology", "heart", "ecg", "echo"], "details": "Assoc. Prof. Zeynep Demir • Weekdays 09:00–16:00. ECG, echocardiography, stress testing, and Holter monitoring." },
    { "id": "p-103", "name": "Ophthalmology (Eye) Clinic", "category": "polyclinic", "zoneId": "z-f1-poly-e", "floor": 1, "x": 60, "y": 10, "tags": ["eye", "ophthalmology", "vision"], "details": "Dr. Murat Sahin • 08:30–16:30. Visual acuity, eye pressure measurement, cataract, and retinal examinations." },
    { "id": "p-104", "name": "ENT Clinic", "category": "polyclinic", "zoneId": "z-f1-poly-e", "floor": 1, "x": 70, "y": 14, "tags": ["ent", "ear", "nose", "throat"], "details": "Dr. Elif Arslan • 08:30–16:30. Ear, nose, and throat examinations, audiometry hearing tests, and endoscopic evaluation." },
    { "id": "p-105", "name": "Blood Draw Unit", "category": "lab", "zoneId": "z-f1-lab", "floor": 1, "x": 8, "y": 34, "tags": ["blood draw", "sample", "lab"], "details": "Hours: 07:30–15:30. Fasting for 8–12 hours is recommended for fasting panels; results are published online." },
    { "id": "p-106", "name": "Biochemistry Laboratory", "category": "lab", "zoneId": "z-f1-lab", "floor": 1, "x": 20, "y": 38, "tags": ["laboratory", "biochemistry", "analysis"], "details": "Routine biochemistry, hormone, CBC, and urinalysis panels. Urgent samples in 45 min, routine tests same day." },
    { "id": "p-107", "name": "Central Elevator (1st Floor)", "category": "transition", "zoneId": "z-f1-elev", "floor": 1, "x": 40, "y": 26, "tags": ["elevator", "lift", "ground", "2nd floor"], "details": "Connects Ground Floor (Emergency, Radiology, Pharmacy) and 2nd Floor (Surgery, Inpatient Wards)." },
    { "id": "p-108", "name": "East Stairs (1st Floor)", "category": "transition", "zoneId": "z-f1-stairs", "floor": 1, "x": 49, "y": 26, "tags": ["stairs", "floor access"], "details": "Quick pedestrian access from the Polyclinics floor to Ground and 2nd floors." },

    { "id": "p-201", "name": "General Surgery Clinic", "category": "polyclinic", "zoneId": "z-f2-surg", "floor": 2, "x": 10, "y": 10, "tags": ["surgery", "general surgery", "clinic"], "details": "Prof. Dr. Kemal Aydin • 09:00–16:00. Pre-op evaluations, follow-up visits, and minor surgical procedures." },
    { "id": "p-202", "name": "Operating Room 1", "category": "surgery", "zoneId": "z-f2-surg", "floor": 2, "x": 22, "y": 14, "tags": ["operating room", "or", "surgery"], "details": "Sterile surgical suite. Authorized medical staff only; relatives receive updates in the 2nd floor waiting lounge." },
    { "id": "p-203", "name": "Coronary ICU", "category": "inpatient", "zoneId": "z-f2-icu", "floor": 2, "x": 60, "y": 12, "tags": ["icu", "intensive care", "coronary"], "details": "24-hour advanced cardiac monitoring. Daily family briefing hours are 13:00–14:00." },
    { "id": "p-204", "name": "Inpatient Room 201", "category": "inpatient", "zoneId": "z-f2-inpat", "floor": 2, "x": 10, "y": 34, "tags": ["room 201", "inpatient", "ward"], "details": "Single-bed ward room with companion chair and nurse call system. Visiting hours: 12:00–14:00 and 18:00–20:00." },
    { "id": "p-205", "name": "Inpatient Room 202", "category": "inpatient", "zoneId": "z-f2-inpat", "floor": 2, "x": 22, "y": 34, "tags": ["room 202", "inpatient", "ward"], "details": "Double-bed ward room. Visiting hours: 12:00–14:00 and 18:00–20:00; up to 2 visitors at a time." },
    { "id": "p-206", "name": "Pediatrics Clinic", "category": "polyclinic", "zoneId": "z-f2-inpat", "floor": 2, "x": 16, "y": 42, "tags": ["pediatrics", "children", "clinic"], "details": "Dr. Deniz Koc • 08:30–16:30. Pediatric care for ages 0–18, growth tracking, and vaccination counseling." },
    { "id": "p-207", "name": "Central Elevator (2nd Floor)", "category": "transition", "zoneId": "z-f2-elev", "floor": 2, "x": 40, "y": 26, "tags": ["elevator", "lift", "ground", "1st floor"], "details": "Access down to Polyclinics (1st Floor) and Main Entrance / Emergency (Ground Floor)." },
    { "id": "p-208", "name": "East Stairs (2nd Floor)", "category": "transition", "zoneId": "z-f2-stairs", "floor": 2, "x": 49, "y": 26, "tags": ["stairs", "floor access"], "details": "Direct stairwell access from Inpatient Wards to 1st and Ground floors." }
  ]
})json";

static const char VENUE_MALL_EN_JSON[] PROGMEM = R"json({
  "schemaVersion": 1,
  "dataVersion": 1,
  "generatedAt": "2026-12-23T00:00:00Z",
  "venue": {
    "id": "mall-001",
    "name": "17-Surda Mall",
    "type": "mall",
    "floor": 0,
    "floors": 3,
    "size": { "width": 100, "depth": 60, "unit": "m" },
    "entrance": { "x": 50, "y": 0 },
    "checkout": { "x": 58, "y": 6 },
    "floorNames": ["Ground Floor", "1st Floor", "2nd Floor"],
    "quickFilters": [
      { "id": "qf-fashion", "label": "Fashion", "category": "fashion", "icon": "shopping_bag" },
      { "id": "qf-food", "label": "Dining", "category": "food", "icon": "restaurant" },
      { "id": "qf-tech", "label": "Tech", "category": "electronics", "icon": "devices" },
      { "id": "qf-cinema", "label": "Cinema", "category": "cinema", "icon": "movie" },
      { "id": "qf-grocery", "label": "Market", "category": "grocery", "icon": "shopping_cart" },
      { "id": "qf-info", "label": "Info Desk", "category": "reception", "icon": "info" }
    ],
    "categoryLabels": {
      "fashion": "Fashion & Apparel",
      "cosmetics": "Cosmetics & Accessories",
      "grocery": "Hypermarket",
      "cafe": "Cafe & Bakery",
      "electronics": "Technology & Electronics",
      "sports": "Sports & Outdoor",
      "home_living": "Home & Living",
      "books": "Books & Stationery",
      "kids": "Kids & Entertainment",
      "cinema": "Cinema",
      "food": "Food Court",
      "reception": "Information & Services",
      "transition": "Floor Access"
    },
    "terminology": {
      "item": "Store / Point",
      "zone": "Area",
      "code": "Unit No"
    }
  },
  "zones": [
    { "id": "z-g-fashion-w", "name": "Fashion & Apparel Corridor", "kind": "fashion", "floor": 0, "rect": { "x": 2, "y": 4, "w": 30, "h": 22 } },
    { "id": "z-g-info", "name": "Main Entrance & Info", "kind": "reception", "floor": 0, "rect": { "x": 38, "y": 4, "w": 24, "h": 12 } },
    { "id": "z-g-cosmetics", "name": "Cosmetics & Accessories", "kind": "cosmetics", "floor": 0, "rect": { "x": 68, "y": 4, "w": 30, "h": 22 } },
    { "id": "z-g-market", "name": "Hypermarket", "kind": "grocery", "floor": 0, "rect": { "x": 2, "y": 32, "w": 34, "h": 24 } },
    { "id": "z-g-cafe", "name": "Ground Cafe & Bakery", "kind": "cafe", "floor": 0, "rect": { "x": 66, "y": 32, "w": 32, "h": 24 } },
    { "id": "z-g-elev", "name": "Central Elevator", "kind": "elevator", "floor": 0, "rect": { "x": 42, "y": 24, "w": 8, "h": 8 } },
    { "id": "z-g-stairs", "name": "Escalator", "kind": "stairs", "floor": 0, "rect": { "x": 52, "y": 24, "w": 8, "h": 8 } },

    { "id": "z-f1-tech", "name": "Technology & Electronics", "kind": "electronics", "floor": 1, "rect": { "x": 2, "y": 4, "w": 34, "h": 22 } },
    { "id": "z-f1-sports", "name": "Sports & Outdoor", "kind": "sports", "floor": 1, "rect": { "x": 64, "y": 4, "w": 34, "h": 22 } },
    { "id": "z-f1-home", "name": "Home & Living", "kind": "home_living", "floor": 1, "rect": { "x": 2, "y": 32, "w": 34, "h": 24 } },
    { "id": "z-f1-books", "name": "Books, Hobby & Kids", "kind": "books", "floor": 1, "rect": { "x": 64, "y": 32, "w": 34, "h": 24 } },
    { "id": "z-f1-elev", "name": "Central Elevator", "kind": "elevator", "floor": 1, "rect": { "x": 42, "y": 24, "w": 8, "h": 8 } },
    { "id": "z-f1-stairs", "name": "Escalator", "kind": "stairs", "floor": 1, "rect": { "x": 52, "y": 24, "w": 8, "h": 8 } },

    { "id": "z-f2-cinema", "name": "Cinema Complex", "kind": "cinema", "floor": 2, "rect": { "x": 2, "y": 4, "w": 36, "h": 24 } },
    { "id": "z-f2-food", "name": "Food Court", "kind": "food", "floor": 2, "rect": { "x": 60, "y": 4, "w": 38, "h": 24 } },
    { "id": "z-f2-play", "name": "Play & Entertainment Zone", "kind": "kids", "floor": 2, "rect": { "x": 2, "y": 34, "w": 36, "h": 22 } },
    { "id": "z-f2-terrace", "name": "Terrace Cafes & Services", "kind": "cafe", "floor": 2, "rect": { "x": 62, "y": 34, "w": 36, "h": 22 } },
    { "id": "z-f2-elev", "name": "Central Elevator", "kind": "elevator", "floor": 2, "rect": { "x": 42, "y": 24, "w": 8, "h": 8 } },
    { "id": "z-f2-stairs", "name": "Escalator", "kind": "stairs", "floor": 2, "rect": { "x": 52, "y": 24, "w": 8, "h": 8 } }
  ],
  "pois": [
    { "id": "m-001", "name": "Info Desk & Lost and Found", "category": "reception", "zoneId": "z-g-info", "floor": 0, "aisle": "Z-01", "x": 50, "y": 10, "tags": ["info", "lost and found", "wheelchair", "stroller"], "details": "Open 10:00–22:00 for visitor guidance, lost & found, and complimentary baby strollers and wheelchairs." },
    { "id": "m-002", "name": "LC Waikiki", "category": "fashion", "zoneId": "z-g-fashion-w", "floor": 0, "aisle": "Z-12", "x": 10, "y": 12, "tags": ["fashion", "clothing", "women", "men", "kids"], "details": "Women's, men's, kids', and baby apparel collections. Hours: 10:00–22:00." },
    { "id": "m-003", "name": "Mavi", "category": "fashion", "zoneId": "z-g-fashion-w", "floor": 0, "aisle": "Z-15", "x": 24, "y": 18, "tags": ["jeans", "denim", "fashion", "apparel"], "details": "Denim, casual wear, and seasonal accessories. In-store hemming service available. Hours: 10:00–22:00." },
    { "id": "m-004", "name": "Gratis", "category": "cosmetics", "zoneId": "z-g-cosmetics", "floor": 0, "aisle": "Z-24", "x": 76, "y": 12, "tags": ["cosmetics", "personal care", "perfume", "makeup"], "details": "Personal care, skincare, makeup, and fragrance products. Hours: 10:00–22:00." },
    { "id": "m-005", "name": "Atasun Optics", "category": "cosmetics", "zoneId": "z-g-cosmetics", "floor": 0, "aisle": "Z-27", "x": 88, "y": 19, "tags": ["glasses", "optics", "sunglasses", "lenses"], "details": "Prescription glasses, sunglasses, and contact lenses with free frame adjustment. Hours: 10:00–22:00." },
    { "id": "m-006", "name": "Migros Hypermarket", "category": "grocery", "zoneId": "z-g-market", "floor": 0, "aisle": "Z-30", "x": 18, "y": 44, "tags": ["market", "supermarket", "grocery", "produce", "bakery"], "details": "Fresh produce, bakery, butcher, deli, and daily essentials with direct parking elevator access. Hours: 09:00–22:00." },
    { "id": "m-007", "name": "Kahve Dunyasi", "category": "cafe", "zoneId": "z-g-cafe", "floor": 0, "aisle": "Z-38", "x": 80, "y": 44, "tags": ["coffee", "chocolate", "cafe", "pastry"], "details": "Turkish coffee, espresso drinks, handmade chocolates, and pastries with open seating. Hours: 09:30–22:00." },
    { "id": "m-008", "name": "Central Elevator (Ground)", "category": "transition", "zoneId": "z-g-elev", "floor": 0, "x": 46, "y": 28, "tags": ["elevator", "lift", "1st floor", "2nd floor", "parking"], "details": "Accessible panoramic elevator connecting Underground Parking, Ground, 1st, and 2nd floors." },
    { "id": "m-009", "name": "Escalator (Ground)", "category": "transition", "zoneId": "z-g-stairs", "floor": 0, "x": 56, "y": 28, "tags": ["escalator", "stairs", "floor access"], "details": "Two-way escalators from the main atrium to the 1st and 2nd floors." },

    { "id": "m-101", "name": "Teknosa", "category": "electronics", "zoneId": "z-f1-tech", "floor": 1, "aisle": "1-04", "x": 12, "y": 14, "tags": ["tech", "phone", "laptop", "tv", "electronics"], "details": "Smartphones, laptops, TVs, small home appliances, and tech support desk. Hours: 10:00–22:00." },
    { "id": "m-102", "name": "MediaMarkt", "category": "electronics", "zoneId": "z-f1-tech", "floor": 1, "aisle": "1-08", "x": 27, "y": 16, "tags": ["electronics", "appliances", "gaming", "headphones"], "details": "Consumer electronics, major appliances, cameras, and gaming gear. Hours: 10:00–22:00." },
    { "id": "m-103", "name": "Decathlon", "category": "sports", "zoneId": "z-f1-sports", "floor": 1, "aisle": "1-14", "x": 74, "y": 14, "tags": ["sports", "camping", "bicycle", "running", "outdoor"], "details": "Camping, hiking, fitness, cycling, and team sports gear with an in-store bike workshop. Hours: 10:00–22:00." },
    { "id": "m-104", "name": "Intersport", "category": "sports", "zoneId": "z-f1-sports", "floor": 1, "aisle": "1-18", "x": 90, "y": 16, "tags": ["sneakers", "sportswear", "fitness"], "details": "Running shoes, activewear, and training accessories. Hours: 10:00–22:00." },
    { "id": "m-105", "name": "Karaca Home", "category": "home_living", "zoneId": "z-f1-home", "floor": 1, "aisle": "1-22", "x": 16, "y": 44, "tags": ["home", "kitchen", "tableware", "bedding"], "details": "Cookware, dinnerware sets, small kitchen appliances, and home textiles. Hours: 10:00–22:00." },
    { "id": "m-106", "name": "D&R Books & Music", "category": "books", "zoneId": "z-f1-books", "floor": 1, "aisle": "1-30", "x": 74, "y": 42, "tags": ["books", "stationery", "vinyl", "hobby"], "details": "Literature, children's books, stationery, board games, and music albums. Hours: 10:00–22:00." },
    { "id": "m-107", "name": "Toyzz Shop", "category": "kids", "zoneId": "z-f1-books", "floor": 1, "aisle": "1-33", "x": 88, "y": 46, "tags": ["toys", "kids", "lego", "gift"], "details": "Educational toys, building sets, and baby products for all ages. Hours: 10:00–22:00." },
    { "id": "m-108", "name": "Central Elevator (1st Floor)", "category": "transition", "zoneId": "z-f1-elev", "floor": 1, "x": 46, "y": 28, "tags": ["elevator", "lift", "ground", "2nd floor"], "details": "Connects Ground Floor (Fashion, Hypermarket) and 2nd Floor (Cinema, Food Court)." },
    { "id": "m-109", "name": "Escalator (1st Floor)", "category": "transition", "zoneId": "z-f1-stairs", "floor": 1, "x": 56, "y": 28, "tags": ["escalator", "stairs", "floor access"], "details": "Direct access from 1st Floor to Ground and 2nd floors." },

    { "id": "m-201", "name": "Paribu Cineverse", "category": "cinema", "zoneId": "z-f2-cinema", "floor": 2, "aisle": "2-01", "x": 20, "y": 16, "tags": ["cinema", "movie", "imax", "tickets"], "details": "8-screen cinema complex featuring IMAX. Box office and concessions open 10:30–23:00." },
    { "id": "m-202", "name": "Kofteci Yusuf", "category": "food", "zoneId": "z-f2-food", "floor": 2, "aisle": "2-12", "x": 70, "y": 14, "tags": ["food", "grill", "meatballs", "restaurant"], "details": "Grilled meatballs, doner, soups, and breakfast with spacious family seating. Hours: 10:00–22:00." },
    { "id": "m-203", "name": "HD Iskender", "category": "food", "zoneId": "z-f2-food", "floor": 2, "aisle": "2-15", "x": 86, "y": 14, "tags": ["iskender", "doner", "food", "restaurant"], "details": "Traditional Iskender kebab and freshly baked flatbread. Hours: 10:00–22:00." },
    { "id": "m-204", "name": "Popeyes", "category": "food", "zoneId": "z-f2-food", "floor": 2, "aisle": "2-18", "x": 78, "y": 22, "tags": ["chicken", "fast food", "burger", "dining"], "details": "Crispy chicken meals and sandwiches with direct access to food court seating. Hours: 10:00–22:00." },
    { "id": "m-205", "name": "Playland Arcade", "category": "kids", "zoneId": "z-f2-play", "floor": 2, "aisle": "2-24", "x": 20, "y": 45, "tags": ["arcade", "kids", "bowling", "games"], "details": "Indoor playground, bowling lanes, and simulator arcade games. Hours: 10:00–22:00." },
    { "id": "m-206", "name": "Starbucks Terrace", "category": "cafe", "zoneId": "z-f2-terrace", "floor": 2, "aisle": "2-30", "x": 74, "y": 44, "tags": ["coffee", "cafe", "terrace", "wi-fi"], "details": "Open-air terrace coffee shop with study tables and power outlets. Hours: 10:00–22:30." },
    { "id": "m-207", "name": "Baby Care & Prayer Room", "category": "reception", "zoneId": "z-f2-terrace", "floor": 2, "aisle": "2-34", "x": 90, "y": 46, "tags": ["baby care", "nursing", "prayer room", "restroom"], "details": "Changing stations, private nursing room, and prayer rooms. Free access during mall hours." },
    { "id": "m-208", "name": "Central Elevator (2nd Floor)", "category": "transition", "zoneId": "z-f2-elev", "floor": 2, "x": 46, "y": 28, "tags": ["elevator", "lift", "ground", "1st floor"], "details": "Access down to 1st Floor, Ground Floor, and underground parking." },
    { "id": "m-209", "name": "Escalator (2nd Floor)", "category": "transition", "zoneId": "z-f2-stairs", "floor": 2, "x": 56, "y": 28, "tags": ["escalator", "stairs", "floor access"], "details": "Access down from 2nd Floor to 1st and Ground floors." }
  ]
})json";

static const char VENUE_MUNICIPALITY_EN_JSON[] PROGMEM = R"json({
  "schemaVersion": 1,
  "dataVersion": 1,
  "generatedAt": "2026-12-23T00:00:00Z",
  "venue": {
    "id": "municipality-001",
    "name": "Canakkale Municipality",
    "type": "municipality",
    "floor": 0,
    "floors": 3,
    "size": { "width": 76, "depth": 48, "unit": "m" },
    "entrance": { "x": 38, "y": 0 },
    "checkout": { "x": 44, "y": 8 },
    "floorNames": ["Ground Floor", "1st Floor", "2nd Floor"],
    "quickFilters": [
      { "id": "qf-desk", "label": "Help Desk", "category": "desk", "icon": "support_agent" },
      { "id": "qf-finance", "label": "Cashier", "category": "finance", "icon": "payments" },
      { "id": "qf-zoning", "label": "Zoning", "category": "zoning", "icon": "architecture" },
      { "id": "qf-license", "label": "Permits", "category": "license", "icon": "verified" },
      { "id": "qf-marriage", "label": "Marriage", "category": "marriage", "icon": "favorite" },
      { "id": "qf-social", "label": "Social", "category": "social", "icon": "volunteer_activism" }
    ],
    "categoryLabels": {
      "desk": "Citizen Help Desk & PR",
      "finance": "Finance & Cashier",
      "marriage": "Marriage Office",
      "police": "Municipal Police",
      "zoning": "Zoning & Urban Planning",
      "license": "Business Permits & Inspection",
      "records": "Records & Archives",
      "infrastructure": "Public Works & Parks",
      "management": "Mayor's Office",
      "council": "City Council & Committees",
      "social": "Culture & Social Affairs",
      "legal": "Legal & IT Support",
      "transition": "Floor Access"
    },
    "terminology": {
      "item": "Department / Unit",
      "zone": "Floor Section",
      "code": "Room No"
    }
  },
  "zones": [
    { "id": "z-g-finance", "name": "Finance & Cashier", "kind": "finance", "floor": 0, "rect": { "x": 2, "y": 4, "w": 20, "h": 20 } },
    { "id": "z-g-desk", "name": "Main Entrance & Help Desk", "kind": "desk", "floor": 0, "rect": { "x": 26, "y": 4, "w": 24, "h": 12 } },
    { "id": "z-g-marriage", "name": "Marriage Registry Office", "kind": "marriage", "floor": 0, "rect": { "x": 54, "y": 4, "w": 20, "h": 20 } },
    { "id": "z-g-police", "name": "Municipal Police & Security", "kind": "police", "floor": 0, "rect": { "x": 2, "y": 28, "w": 24, "h": 16 } },
    { "id": "z-g-wait", "name": "Waiting Lounge & Cafe", "kind": "waiting", "floor": 0, "rect": { "x": 50, "y": 28, "w": 24, "h": 16 } },
    { "id": "z-g-elev", "name": "Central Elevator", "kind": "elevator", "floor": 0, "rect": { "x": 32, "y": 21, "w": 7, "h": 8 } },
    { "id": "z-g-stairs", "name": "Main Stairs", "kind": "stairs", "floor": 0, "rect": { "x": 41, "y": 21, "w": 6, "h": 8 } },

    { "id": "z-f1-zoning", "name": "Zoning & Urban Planning", "kind": "zoning", "floor": 1, "rect": { "x": 2, "y": 4, "w": 26, "h": 18 } },
    { "id": "z-f1-license", "name": "Permits & Inspection", "kind": "license", "floor": 1, "rect": { "x": 48, "y": 4, "w": 26, "h": 18 } },
    { "id": "z-f1-records", "name": "Records & Document Filing", "kind": "records", "floor": 1, "rect": { "x": 2, "y": 26, "w": 26, "h": 18 } },
    { "id": "z-f1-infra", "name": "Public Works & Parks", "kind": "infrastructure", "floor": 1, "rect": { "x": 48, "y": 26, "w": 26, "h": 18 } },
    { "id": "z-f1-elev", "name": "Central Elevator", "kind": "elevator", "floor": 1, "rect": { "x": 32, "y": 21, "w": 7, "h": 8 } },
    { "id": "z-f1-stairs", "name": "Main Stairs", "kind": "stairs", "floor": 1, "rect": { "x": 41, "y": 21, "w": 6, "h": 8 } },

    { "id": "z-f2-mgmt", "name": "Mayor's Office & Cabinet", "kind": "management", "floor": 2, "rect": { "x": 2, "y": 4, "w": 26, "h": 18 } },
    { "id": "z-f2-council", "name": "City Council Hall", "kind": "council", "floor": 2, "rect": { "x": 48, "y": 4, "w": 26, "h": 18 } },
    { "id": "z-f2-social", "name": "Culture & Social Affairs", "kind": "social", "floor": 2, "rect": { "x": 2, "y": 26, "w": 26, "h": 18 } },
    { "id": "z-f2-legal", "name": "Legal & IT Department", "kind": "legal", "floor": 2, "rect": { "x": 48, "y": 26, "w": 26, "h": 18 } },
    { "id": "z-f2-elev", "name": "Central Elevator", "kind": "elevator", "floor": 2, "rect": { "x": 32, "y": 21, "w": 7, "h": 8 } },
    { "id": "z-f2-stairs", "name": "Main Stairs", "kind": "stairs", "floor": 2, "rect": { "x": 41, "y": 21, "w": 6, "h": 8 } }
  ],
  "pois": [
    { "id": "b-001", "name": "Citizen Help Desk & PR", "category": "desk", "zoneId": "z-g-desk", "floor": 0, "aisle": "Z-01", "x": 38, "y": 10, "tags": ["help desk", "info", "application", "request"], "details": "Weekdays 08:30–17:00. Petition intake, citizen requests, queue tickets, and department directions." },
    { "id": "b-002", "name": "Property & Environmental Tax Cashier", "category": "finance", "zoneId": "z-g-finance", "floor": 0, "aisle": "Z-04", "x": 10, "y": 10, "tags": ["cashier", "property tax", "payment", "finance"], "details": "Property, sanitation, and signage tax declarations and payments. Cash and credit cards accepted. 08:30–16:30." },
    { "id": "b-003", "name": "Fees & Balance Inquiry Desk", "category": "finance", "zoneId": "z-g-finance", "floor": 0, "aisle": "Z-06", "x": 14, "y": 18, "tags": ["balance", "installment", "fees", "tax"], "details": "Account registration, tax exemption applications, installment plans, and clearance certificates. 08:30–17:00." },
    { "id": "b-004", "name": "Marriage Registry Desk", "category": "marriage", "zoneId": "z-g-marriage", "floor": 0, "aisle": "Z-10", "x": 64, "y": 14, "tags": ["marriage", "wedding", "appointment", "registry"], "details": "Marriage license applications and ceremony scheduling. Bring national ID, health report, and 4 photos. 08:30–16:30." },
    { "id": "b-005", "name": "Municipal Police Desk", "category": "police", "zoneId": "z-g-police", "floor": 0, "aisle": "Z-14", "x": 14, "y": 36, "tags": ["police", "inspection", "complaint", "security"], "details": "Market inspections, noise complaints, and public order requests. 24/7 rapid response team on duty." },
    { "id": "b-006", "name": "Accessibility & Senior Support", "category": "desk", "zoneId": "z-g-wait", "floor": 0, "aisle": "Z-18", "x": 62, "y": 36, "tags": ["accessibility", "senior", "escort", "support"], "details": "Priority service assistance, sign-language support, and in-building escort service. Weekdays 08:30–17:00." },
    { "id": "b-007", "name": "Central Elevator (Ground)", "category": "transition", "zoneId": "z-g-elev", "floor": 0, "x": 35, "y": 25, "tags": ["elevator", "lift", "1st floor", "2nd floor"], "details": "Accessible elevator connecting Ground, 1st Floor (Zoning, Permits, Public Works), and 2nd Floor (Mayor, Council)." },
    { "id": "b-008", "name": "Main Stairs (Ground)", "category": "transition", "zoneId": "z-g-stairs", "floor": 0, "x": 44, "y": 25, "tags": ["stairs", "floor access"], "details": "Main hall stairwell with direct access to all floors." },

    { "id": "b-101", "name": "Zoning Status & Urban Planning", "category": "zoning", "zoneId": "z-f1-zoning", "floor": 1, "aisle": "101", "x": 10, "y": 10, "tags": ["zoning", "parcel", "planning", "deed"], "details": "Zoning certificates, parcel inquiries, plan notes, and lot subdivision applications. Weekdays 08:30–17:00." },
    { "id": "b-102", "name": "Building Permits & Occupancy", "category": "zoning", "zoneId": "z-f1-zoning", "floor": 1, "aisle": "104", "x": 20, "y": 16, "tags": ["building permit", "occupancy", "construction", "blueprint"], "details": "Architectural plan approval, occupancy permits, and condominium filings. Submissions: 09:00–16:00." },
    { "id": "b-103", "name": "Business License & Permits", "category": "license", "zoneId": "z-f1-license", "floor": 1, "aisle": "110", "x": 58, "y": 11, "tags": ["license", "business", "permit", "inspection"], "details": "Commercial business opening licenses, transfers, and address change applications. 08:30–17:00." },
    { "id": "b-104", "name": "Addressing & House Numbering", "category": "license", "zoneId": "z-f1-license", "floor": 1, "aisle": "114", "x": 66, "y": 17, "tags": ["address", "door number", "registry"], "details": "Official address code lookup, new building door number assignment, and unit registration. 08:30–17:00." },
    { "id": "b-105", "name": "Records & Document Filing", "category": "records", "zoneId": "z-f1-records", "floor": 1, "aisle": "120", "x": 15, "y": 35, "tags": ["documents", "petition", "records", "archive"], "details": "Official petition submission, incoming/outgoing document tracking, and archive requests. 08:30–17:00." },
    { "id": "b-106", "name": "Public Works & Infrastructure", "category": "infrastructure", "zoneId": "z-f1-infra", "floor": 1, "aisle": "126", "x": 61, "y": 35, "tags": ["public works", "roads", "sidewalk", "parks"], "details": "Road paving, sidewalk repair, stormwater drainage, and park maintenance planning unit. 08:30–17:00." },
    { "id": "b-107", "name": "Central Elevator (1st Floor)", "category": "transition", "zoneId": "z-f1-elev", "floor": 1, "x": 35, "y": 25, "tags": ["elevator", "lift", "ground", "2nd floor"], "details": "Connects Ground Floor (Help Desk, Cashier, Marriage) and 2nd Floor (Mayor, Council, Social Affairs)." },
    { "id": "b-108", "name": "Main Stairs (1st Floor)", "category": "transition", "zoneId": "z-f1-stairs", "floor": 1, "x": 44, "y": 25, "tags": ["stairs", "floor access"], "details": "Pedestrian access from 1st Floor to Ground and 2nd floors." },

    { "id": "b-201", "name": "Mayor's Private Office", "category": "management", "zoneId": "z-f2-mgmt", "floor": 2, "aisle": "201", "x": 15, "y": 13, "tags": ["mayor", "office", "appointment", "protocol"], "details": "Appointments with the Mayor and Deputy Mayors, protocol, and official invitations. 08:30–17:00." },
    { "id": "b-202", "name": "City Council Hall", "category": "council", "zoneId": "z-f2-council", "floor": 2, "aisle": "205", "x": 61, "y": 13, "tags": ["council", "meeting", "committee", "session"], "details": "Monthly public City Council sessions are held here during the first week of each month." },
    { "id": "b-203", "name": "Culture & Social Affairs", "category": "social", "zoneId": "z-f2-social", "floor": 2, "aisle": "210", "x": 10, "y": 33, "tags": ["culture", "courses", "events", "arts", "sports"], "details": "Vocational courses, cultural events, and youth/sports club registrations. 08:30–17:00." },
    { "id": "b-204", "name": "Social Assistance Unit", "category": "social", "zoneId": "z-f2-social", "floor": 2, "aisle": "212", "x": 20, "y": 39, "tags": ["social aid", "support", "scholarship", "family"], "details": "Social support cards, education grants, home care, and meal assistance applications. Apply in person with ID." },
    { "id": "b-205", "name": "Legal Affairs Directorate", "category": "legal", "zoneId": "z-f2-legal", "floor": 2, "aisle": "218", "x": 56, "y": 34, "tags": ["legal", "attorney", "mediation"], "details": "Municipal legal counseling, notices, and case information unit. 08:30–17:00." },
    { "id": "b-206", "name": "E-Municipality & IT Support", "category": "legal", "zoneId": "z-f2-legal", "floor": 2, "aisle": "221", "x": 66, "y": 39, "tags": ["e-municipality", "online", "it support", "digital"], "details": "Online portal verification, digital payment support, and e-application technical help desk." },
    { "id": "b-207", "name": "Central Elevator (2nd Floor)", "category": "transition", "zoneId": "z-f2-elev", "floor": 2, "x": 35, "y": 25, "tags": ["elevator", "lift", "ground", "1st floor"], "details": "Access down to 1st and Ground floors." },
    { "id": "b-208", "name": "Main Stairs (2nd Floor)", "category": "transition", "zoneId": "z-f2-stairs", "floor": 2, "x": 44, "y": 25, "tags": ["stairs", "floor access"], "details": "Stairwell down to 1st and Ground floors." }
  ]
})json";

static const char VENUE_WAREHOUSE_EN_JSON[] PROGMEM = R"json({
  "schemaVersion": 1,
  "dataVersion": 1,
  "generatedAt": "2026-12-23T00:00:00Z",
  "venue": {
    "id": "warehouse-001",
    "name": "Canakkale Deneyap Warehouse",
    "type": "warehouse",
    "floor": 0,
    "floors": 1,
    "size": { "width": 50, "depth": 28, "unit": "m" },
    "entrance": { "x": 2, "y": 10.3 },
    "checkout": { "x": 42, "y": 3.25 },
    "floorNames": ["Ground Floor"],
    "quickFilters": [
      { "id": "qf-mcu", "label": "Boards", "category": "microcontroller", "icon": "memory" },
      { "id": "qf-sensor", "label": "Sensors", "category": "sensor", "icon": "sensors" },
      { "id": "qf-motor", "label": "Motors", "category": "actuator", "icon": "precision_manufacturing" },
      { "id": "qf-mech", "label": "Mechanics", "category": "mechanical", "icon": "handyman" },
      { "id": "qf-power", "label": "Power", "category": "power", "icon": "battery_charging_full" },
      { "id": "qf-tools", "label": "Tools", "category": "tools", "icon": "build" },
      { "id": "qf-3d", "label": "3D Print", "category": "printing3d", "icon": "view_in_ar" },
      { "id": "qf-dispatch", "label": "Dispatch", "category": "dispatch", "icon": "inventory_2" }
    ],
    "categoryLabels": {
      "microcontroller": "Microcontrollers & Boards",
      "sensor": "Sensors & Displays",
      "actuator": "Motors & Drivers",
      "mechanical": "Mechanics & Chassis",
      "power": "Power, Batteries & Cables",
      "tools": "Hand Tools & Measurement",
      "printing3d": "3D Printing & Filament",
      "dispatch": "Inventory & Dispatch"
    },
    "terminology": {
      "item": "Item / Equipment",
      "zone": "Rack / Zone",
      "code": "Rack Code"
    }
  },
  "zones": [
    { "id": "z-sol-raf", "name": "Rack A • Cables & Consumables", "kind": "aisle", "floor": 0, "rect": { "x": 1, "y": 16, "w": 4, "h": 11 } },
    { "id": "z-ust-1", "name": "Rack B • Deneyap & ESP32", "kind": "aisle", "floor": 0, "rect": { "x": 6, "y": 22, "w": 10, "h": 5 } },
    { "id": "z-ust-2", "name": "Rack C • Sensors & Displays", "kind": "aisle", "floor": 0, "rect": { "x": 17, "y": 22, "w": 10, "h": 5 } },
    { "id": "z-ust-3", "name": "Rack D • Power & Batteries", "kind": "aisle", "floor": 0, "rect": { "x": 28, "y": 22, "w": 10, "h": 5 } },
    { "id": "z-ust-4", "name": "Rack E • 3D Print & Filament", "kind": "aisle", "floor": 0, "rect": { "x": 39, "y": 22, "w": 10, "h": 5 } },

    { "id": "z-orta-1", "name": "Rack F • Motors & Drivers", "kind": "aisle", "floor": 0, "rect": { "x": 13, "y": 6, "w": 5, "h": 12 } },
    { "id": "z-orta-2", "name": "Rack G • Mechanics & Chassis", "kind": "aisle", "floor": 0, "rect": { "x": 18.5, "y": 6, "w": 5, "h": 12 } },

    { "id": "z-alt-1", "name": "Rack H • Hand Tools", "kind": "aisle", "floor": 0, "rect": { "x": 2.5, "y": 1, "w": 10.5, "h": 4.5 } },
    { "id": "z-alt-2", "name": "Rack I • Measurement & Care", "kind": "aisle", "floor": 0, "rect": { "x": 24, "y": 1, "w": 11, "h": 4.5 } },
    { "id": "z-alt-3", "name": "Inventory & Dispatch Desk", "kind": "checkout", "floor": 0, "rect": { "x": 36.5, "y": 1, "w": 11, "h": 4.5 } }
  ],
  "pois": [
    { "id": "d-001", "name": "Jumper Wires, Resistors & LED Box", "category": "power", "zoneId": "z-sol-raf", "floor": 0, "aisle": "A-01", "x": 3, "y": 24, "tags": ["jumper", "wire", "resistor", "capacitor", "led", "components"], "details": "Male-male, male-female, and female-female jumper wires, 220Ω–100kΩ resistor drawers, and LED assortments." },
    { "id": "d-002", "name": "Heat Shrink, Headers & Connectors", "category": "power", "zoneId": "z-sol-raf", "floor": 0, "aisle": "A-02", "x": 3, "y": 19, "tags": ["heat shrink", "header", "terminal", "usb cable", "consumables"], "details": "Heat-shrink tubing, male/female pin headers, screw terminals, JST connectors, and USB-C data cables." },

    { "id": "d-003", "name": "Deneyap Kart & ESP32 Kits", "category": "microcontroller", "zoneId": "z-ust-1", "floor": 0, "aisle": "B-01", "x": 9, "y": 24.5, "tags": ["deneyap kart", "esp32", "wi-fi", "bluetooth", "microcontroller"], "details": "Deneyap Kart 1A v2, Deneyap Mini, and ESP32 DevKit V1 boards stored in anti-static ESD bins." },
    { "id": "d-004", "name": "Arduino Uno / Nano & Breadboards", "category": "microcontroller", "zoneId": "z-ust-1", "floor": 0, "aisle": "B-02", "x": 13.5, "y": 24.5, "tags": ["arduino", "uno", "nano", "breadboard", "prototype"], "details": "830-pin and 400-pin breadboards, Arduino Uno R3 and Nano boards, and starter prototyping kits." },

    { "id": "d-005", "name": "Distance, IMU & Temp Sensors", "category": "sensor", "zoneId": "z-ust-2", "floor": 0, "aisle": "C-01", "x": 20, "y": 24.5, "tags": ["sensor", "hc-sr04", "imu", "mpu6050", "dht22", "ultrasonic"], "details": "HC-SR04 ultrasonic rangefinders, MPU6050 IMUs, DHT22/BME280 temp-humidity, line-tracking, and gas sensors." },
    { "id": "d-006", "name": "I2C 2x16 LCD & OLED Displays", "category": "sensor", "zoneId": "z-ust-2", "floor": 0, "aisle": "C-02", "x": 24.5, "y": 24.5, "tags": ["lcd", "i2c", "oled", "display", "button", "buzzer"], "details": "PCF8574 I2C 2x16 character LCDs, 0.96-inch SSD1306 OLED screens, tactile pushbuttons, and buzzer kits." },

    { "id": "d-007", "name": "18650 Li-Ion & 3S LiPo Batteries", "category": "power", "zoneId": "z-ust-3", "floor": 0, "aisle": "D-01", "x": 31, "y": 24.5, "tags": ["battery", "lipo", "18650", "charger", "bms"], "details": "2S/3S LiPo packs in fireproof safe bags, 18650 holders, TP4056 modules, and balance chargers." },
    { "id": "d-008", "name": "5V / 12V Adapters & Buck-Boost", "category": "power", "zoneId": "z-ust-3", "floor": 0, "aisle": "D-02", "x": 35.5, "y": 24.5, "tags": ["adapter", "power supply", "lm2596", "regulator", "voltage"], "details": "5V 3A / 12V 5A power adapters, LM2596 buck converters, MT3608 boost modules, and bench power supplies." },

    { "id": "d-009", "name": "PLA / PETG Filament Spools", "category": "printing3d", "zoneId": "z-ust-4", "floor": 0, "aisle": "E-01", "x": 42, "y": 24.5, "tags": ["filament", "pla", "petg", "tpu", "3d printer"], "details": "1.75 mm PLA, PETG, and flexible TPU spools stored in a dry cabinet (black, white, red, blue, gray)." },
    { "id": "d-010", "name": "Nozzles, Beds & 3D Printer Spares", "category": "printing3d", "zoneId": "z-ust-4", "floor": 0, "aisle": "E-02", "x": 46.5, "y": 24.5, "tags": ["nozzle", "hotend", "pei sheet", "spatula", "spare parts"], "details": "0.4 mm / 0.6 mm brass nozzles, magnetic PEI build plates, PTFE tubing, spatulas, and cleaning needles." },

    { "id": "d-011", "name": "SG90 & MG996R Servo Motors", "category": "actuator", "zoneId": "z-orta-1", "floor": 0, "aisle": "F-01", "x": 15.5, "y": 15, "tags": ["servo", "sg90", "mg996r", "robot arm", "motor"], "details": "Micro SG90 plastic-gear and high-torque MG996R metal-gear servos with horn accessories." },
    { "id": "d-012", "name": "Geared DC & Stepper Motors", "category": "actuator", "zoneId": "z-orta-1", "floor": 0, "aisle": "F-02", "x": 15.5, "y": 11.5, "tags": ["dc motor", "stepper", "nema17", "gearbox", "encoder"], "details": "6V/12V yellow geared DC motors, N20 micro metal gearmotors, and NEMA 17 stepper motors." },
    { "id": "d-013", "name": "L298N & TB6612 Motor Drivers", "category": "actuator", "zoneId": "z-orta-1", "floor": 0, "aisle": "F-03", "x": 15.5, "y": 8.5, "tags": ["driver", "l298n", "tb6612", "a4988", "relay"], "details": "Dual-channel L298N and TB6612FNG DC motor drivers, A4988 stepper drivers, and 5V relay modules." },

    { "id": "d-014", "name": "Robot Chassis & Wheel Kits", "category": "mechanical", "zoneId": "z-orta-2", "floor": 0, "aisle": "G-01", "x": 21, "y": 14.5, "tags": ["chassis", "wheels", "caster", "acrylic", "mechanics"], "details": "2WD/4WD acrylic and aluminum robot chassis kits, silicone tires, caster wheels, and motor brackets." },
    { "id": "d-015", "name": "M3/M4 Screws, Nuts & Bearings", "category": "mechanical", "zoneId": "z-orta-2", "floor": 0, "aisle": "G-02", "x": 21, "y": 9.5, "tags": ["screws", "nuts", "bearings", "standoffs", "hardware"], "details": "M2/M3/M4 hex socket screw & nut organizers, brass/nylon standoffs, bearings, and pulley-belt sets." },

    { "id": "d-016", "name": "Soldering Station & Solder Wire", "category": "tools", "zoneId": "z-alt-1", "floor": 0, "aisle": "H-01", "x": 5.5, "y": 3.25, "tags": ["soldering", "solder", "flux", "pump", "magnifier"], "details": "Temperature-controlled soldering stations, lead-free solder wire, desoldering pumps, and helping-hand stands." },
    { "id": "d-017", "name": "Pliers, Wire Cutters & Screwdrivers", "category": "tools", "zoneId": "z-alt-1", "floor": 0, "aisle": "H-02", "x": 10, "y": 3.25, "tags": ["pliers", "cutter", "screwdriver", "stripper", "hand tools"], "details": "Flush wire cutters, needle-nose pliers, wire strippers, hex key sets, and precision screwdrivers." },

    { "id": "d-018", "name": "Digital Multimeter & Oscilloscope", "category": "tools", "zoneId": "z-alt-2", "floor": 0, "aisle": "I-01", "x": 27.5, "y": 3.25, "tags": ["multimeter", "oscilloscope", "logic analyzer", "measurement"], "details": "Auto-ranging digital multimeters, USB logic analyzers, and portable pocket oscilloscopes." },
    { "id": "d-019", "name": "Hot Glue, Caliper & Maintenance Kit", "category": "tools", "zoneId": "z-alt-2", "floor": 0, "aisle": "I-02", "x": 32, "y": 3.25, "tags": ["glue gun", "caliper", "tape", "maintenance"], "details": "Hot-melt glue guns, digital vernier calipers, electrical/double-sided tape, and contact cleaner." },

    { "id": "d-020", "name": "Equipment Dispatch & Check-Out Desk", "category": "dispatch", "zoneId": "z-alt-3", "floor": 0, "aisle": "T-01", "x": 42, "y": 3.25, "tags": ["dispatch", "checkout", "inventory", "return", "barcode"], "details": "Project team equipment check-out, inventory logging, return inspection, and low-stock reporting desk." }
  ]
})json";

#endif  // VENUE_DATA_EN_H
