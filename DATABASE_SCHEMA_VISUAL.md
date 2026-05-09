# 📊 Firebase Database Schema - Visual Guide

## 🌳 Database Tree Structure

```
gaurakshak-9a785-default-rtdb (Root)
│
└── cows/
    ├── GR001/
    │   └── history/
    │       ├── pt_1/
    │       │   ├── AcX: 0.2
    │       │   ├── AcY: 0.1
    │       │   ├── AcZ: 9.7
    │       │   ├── GyX: 3000
    │       │   ├── GyY: 2600
    │       │   ├── GyZ: 2200
    │       │   ├── DS18B20_Temp: 38.4
    │       │   ├── MPU_Temp: 34.5
    │       │   └── timestamp: 1704067200
    │       │
    │       ├── pt_2/
    │       │   ├── AcX: 0.3
    │       │   ├── AcY: 0.2
    │       │   ├── AcZ: 9.8
    │       │   ├── GyX: 3200
    │       │   ├── GyY: 2800
    │       │   ├── GyZ: 2400
    │       │   ├── DS18B20_Temp: 38.6
    │       │   ├── MPU_Temp: 34.7
    │       │   └── timestamp: 1704067500
    │       │
    │       └── pt_3/ ... (more points)
    │
    ├── GR002/
    │   └── history/
    │       ├── pt_1/ ... (sensor data)
    │       └── pt_2/ ... (sensor data)
    │
    └── GR003/
        └── history/
            ├── pt_1/ ... (sensor data)
            └── pt_2/ ... (sensor data)
```

---

## 📋 Schema Breakdown

### Level 1: Root Collection
```
/cows
```
- **Type:** Object
- **Purpose:** Container for all cow data
- **Children:** Cow IDs (GR001, GR002, etc.)

### Level 2: Cow Document
```
/cows/{cowId}
```
- **Example:** `/cows/GR001`
- **Type:** Object
- **Required Fields:** `history`
- **Naming:** Any string (recommended: GR### format)

### Level 3: History Collection
```
/cows/{cowId}/history
```
- **Example:** `/cows/GR001/history`
- **Type:** Object
- **Purpose:** Stores all sensor readings for this cow
- **Children:** Data point IDs (pt_1, pt_2, etc.)

### Level 4: Data Point Document
```
/cows/{cowId}/history/{pointId}
```
- **Example:** `/cows/GR001/history/pt_1`
- **Type:** Object
- **Required Fields:** 9 sensor fields + timestamp

---

## 🔢 Field Specifications

### Accelerometer Data (Motion Sensor)

| Field | Type | Range | Unit | Description |
|-------|------|-------|------|-------------|
| `AcX` | Float | -2.0 to 2.0 | g | X-axis acceleration |
| `AcY` | Float | -2.0 to 2.0 | g | Y-axis acceleration |
| `AcZ` | Float | 8.0 to 11.0 | g | Z-axis (gravity ~9.8) |

**Example Values:**
```json
{
  "AcX": 0.2,
  "AcY": 0.1,
  "AcZ": 9.7
}
```

### Gyroscope Data (Rotation Sensor)

| Field | Type | Range | Unit | Description |
|-------|------|-------|------|-------------|
| `GyX` | Integer | 0 to 10000 | °/s | X-axis rotation |
| `GyY` | Integer | 0 to 10000 | °/s | Y-axis rotation |
| `GyZ` | Integer | 0 to 10000 | °/s | Z-axis rotation |

**Example Values:**
```json
{
  "GyX": 3000,
  "GyY": 2600,
  "GyZ": 2200
}
```

### Temperature Data

| Field | Type | Range | Unit | Description |
|-------|------|-------|------|-------------|
| `DS18B20_Temp` | Float | 35.0 to 42.0 | °C | Body temperature |
| `MPU_Temp` | Float | 30.0 to 40.0 | °C | Sensor temperature |

**Example Values:**
```json
{
  "DS18B20_Temp": 38.4,
  "MPU_Temp": 34.5
}
```

**Health Ranges:**
- **Normal:** 38.0°C - 39.0°C
- **Warning:** 38.0°C - 38.5°C or 39.0°C - 39.5°C
- **Critical:** < 38.0°C or > 39.5°C

### Timestamp

| Field | Type | Format | Description |
|-------|------|--------|-------------|
| `timestamp` | Integer | Unix seconds | When data was recorded |

**Example:**
```json
{
  "timestamp": 1704067200
}
```

**Convert to Date:**
```javascript
// JavaScript
new Date(1704067200 * 1000) // Mon Jan 01 2024 00:00:00

// Python
from datetime import datetime
datetime.fromtimestamp(1704067200) # 2024-01-01 00:00:00
```

---

## 🎯 Complete Example Document

```json
{
  "cows": {
    "GR001": {
      "history": {
        "pt_1": {
          "AcX": 0.2,
          "AcY": 0.1,
          "AcZ": 9.7,
          "GyX": 3000,
          "GyY": 2600,
          "GyZ": 2200,
          "DS18B20_Temp": 38.4,
          "MPU_Temp": 34.5,
          "timestamp": 1704067200
        }
      }
    }
  }
}
```

---

## 📊 Data Flow in Your App

```
┌─────────────────────────────────────────────────────────┐
│              FIREBASE REALTIME DATABASE                  │
│                                                          │
│  /cows/GR001/history/pt_1                               │
│  {                                                       │
│    AcX: 0.2, AcY: 0.1, AcZ: 9.7,                       │
│    GyX: 3000, GyY: 2600, GyZ: 2200,                    │
│    DS18B20_Temp: 38.4, MPU_Temp: 34.5,                 │
│    timestamp: 1704067200                                │
│  }                                                       │
└─────────────────────────────────────────────────────────┘
                         ↓
                   (Real-time sync)
                         ↓
┌─────────────────────────────────────────────────────────┐
│              YOUR REACT APP                              │
│                                                          │
│  const cowsRef = ref(database, 'cows');                 │
│  onValue(cowsRef, (snapshot) => {                       │
│    const data = snapshot.val();                         │
│    // Process data...                                   │
│  });                                                     │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│              DATA PROCESSING                             │
│                                                          │
│  • Calculate activity level                             │
│  • Determine health status                              │
│  • Generate alerts                                      │
│  • Prepare chart data                                   │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│              UI DISPLAY                                  │
│                                                          │
│  • Dashboard stats                                      │
│  • Temperature charts                                   │
│  • Activity charts                                      │
│  • Health badges                                        │
│  • Alert notifications                                  │
└─────────────────────────────────────────────────────────┘
```

---

## 🔄 How Activity is Calculated

Your app calculates activity from accelerometer and gyroscope:

```javascript
// Step 1: Calculate accelerometer magnitude
const accelMagnitude = Math.sqrt(
  AcX ** 2 + AcY ** 2 + AcZ ** 2
);
// Example: √(0.2² + 0.1² + 9.7²) = 9.702

// Step 2: Calculate gyroscope magnitude
const gyroMagnitude = Math.sqrt(
  GyX ** 2 + GyY ** 2 + GyZ ** 2
);
// Example: √(3000² + 2600² + 2200²) = 4583

// Step 3: Combined activity level
const activity = (accelMagnitude + gyroMagnitude) / 2;
// Example: (9.702 + 4583) / 2 = 2296
```

**Activity Ranges:**
- **Low Activity:** < 5000 (may need health check)
- **Normal Activity:** 5000 - 15000 (healthy)
- **High Activity:** > 15000 (unusual, check for distress)

---

## 🎨 Health Status Logic

```javascript
let health: 'healthy' | 'warning' | 'critical';

if (DS18B20_Temp > 39 || activity > 15000) {
  health = 'critical';  // 🔴 Red badge
} else if (DS18B20_Temp > 38 || activity < 5000) {
  health = 'warning';   // 🟡 Yellow badge
} else {
  health = 'healthy';   // 🟢 Green badge
}
```

---

## 📝 Naming Conventions

### Cow IDs
- **Format:** `GR###` (Gau-Rakshak + number)
- **Examples:** GR001, GR002, GR003, GR004, GR005
- **Alternative:** Any string (COW001, BELLA, etc.)

### Data Point IDs
- **Format:** `pt_#` (point + number)
- **Examples:** pt_1, pt_2, pt_3, pt_4, pt_5
- **Alternative:** Timestamp-based (ts_1704067200)

### Best Practices
- Use consistent naming
- Keep IDs short and readable
- Use sequential numbers for easy sorting
- Avoid special characters

---

## 🚀 Quick Start Commands

### Add New Cow (Firebase Console)
1. Go to: `/cows`
2. Click **+** button
3. Name: `GR004`
4. Add child: `history`
5. Add child: `pt_1`
6. Add all 9 sensor fields

### Add New Data Point (Firebase Console)
1. Go to: `/cows/GR001/history`
2. Click **+** button
3. Name: `pt_6`
4. Add all 9 sensor fields

### Bulk Import (Firebase Console)
1. Click **⋮** (three dots)
2. Select "Import JSON"
3. Choose `firebase-sample-data.json`
4. Click "Import"

---

## ✅ Validation Rules

Your data must follow these rules:

```javascript
// Required fields (all must exist)
const requiredFields = [
  'AcX', 'AcY', 'AcZ',
  'GyX', 'GyY', 'GyZ',
  'DS18B20_Temp', 'MPU_Temp',
  'timestamp'
];

// Data types
AcX, AcY, AcZ: Number (float)
GyX, GyY, GyZ: Number (integer)
DS18B20_Temp, MPU_Temp: Number (float)
timestamp: Number (integer, Unix seconds)

// Value ranges
DS18B20_Temp: 30-45°C (realistic cow temperature)
timestamp: <= current time (can't be in future)
```

---

## 🔍 Query Examples

### Get All Cows
```javascript
const cowsRef = ref(database, 'cows');
onValue(cowsRef, (snapshot) => {
  const data = snapshot.val();
  console.log(data);
});
```

### Get Specific Cow
```javascript
const cowRef = ref(database, 'cows/GR001');
onValue(cowRef, (snapshot) => {
  const data = snapshot.val();
  console.log(data);
});
```

### Get Latest Data Point
```javascript
const historyRef = ref(database, 'cows/GR001/history');
onValue(historyRef, (snapshot) => {
  const history = snapshot.val();
  const points = Object.values(history);
  const latest = points.sort((a, b) => b.timestamp - a.timestamp)[0];
  console.log(latest);
});
```

---

## 📊 Sample Data Summary

**Included in `firebase-sample-data.json`:**

- **3 Cows:** GR001, GR002, GR003
- **5 Data Points** per cow
- **Total Records:** 15 sensor readings
- **Time Range:** 20 minutes (5-min intervals)
- **Health Status:**
  - GR001: Healthy (temp ~38.5°C)
  - GR002: Warning (temp ~39.4°C)
  - GR003: Healthy (temp ~38.0°C)

---

**Ready to import!** 🎉

Use `firebase-sample-data.json` to get started immediately!
