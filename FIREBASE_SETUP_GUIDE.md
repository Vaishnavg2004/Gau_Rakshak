# 🔥 Firebase Realtime Database Setup Guide

## 📋 Current Status

**Your Firebase Configuration (Already in code):**
- **Project ID:** `gaurakshak-9a785`
- **Database URL:** `https://gaurakshak-9a785-default-rtdb.firebaseio.com`
- **API Key:** `AIzaSyCDId8q8A4KgeyUOvnEk2sxDJLM8GflQ_0`
- **Region:** Default (US)

**File Location:** `D:\project\Gau-Rakshak\src\lib\firebase.ts`

---

## 🎯 Step-by-Step Firebase Setup

### Step 1: Access Firebase Console

1. Go to: https://console.firebase.google.com
2. Find your project: **gaurakshak-9a785**
3. Click on "Realtime Database" in left sidebar

### Step 2: Create Database (If Not Exists)

1. Click "Create Database"
2. Choose location: **United States (us-central1)** (recommended)
3. Start in **Test Mode** (for development)
4. Click "Enable"

### Step 3: Set Database Rules (Important!)

Go to "Rules" tab and paste this:

```json
{
  "rules": {
    ".read": true,
    ".write": true
  }
}
```

⚠️ **Warning:** These rules allow anyone to read/write. For production, use proper authentication!

**Production Rules (Later):**
```json
{
  "rules": {
    "cows": {
      ".read": true,
      "$cowId": {
        ".write": "auth != null"
      }
    }
  }
}
```

---

## 📊 Complete Database Schema

Based on your code analysis, here's the EXACT schema your app expects:

### **Root Structure:**

```
gaurakshak-9a785-default-rtdb/
├── cows/
│   ├── GR001/
│   ├── GR002/
│   ├── GR003/
│   └── ... (more cows)
```

### **Detailed Schema:**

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
        },
        "pt_2": {
          "AcX": 0.3,
          "AcY": 0.2,
          "AcZ": 9.8,
          "GyX": 3200,
          "GyY": 2800,
          "GyZ": 2400,
          "DS18B20_Temp": 38.6,
          "MPU_Temp": 34.7,
          "timestamp": 1704067500
        }
      }
    },
    "GR002": {
      "history": {
        "pt_1": {
          "AcX": 0.25,
          "AcY": 0.15,
          "AcZ": 9.75,
          "GyX": 3100,
          "GyY": 2700,
          "GyZ": 2300,
          "DS18B20_Temp": 39.2,
          "MPU_Temp": 35.1,
          "timestamp": 1704067200
        }
      }
    }
  }
}
```

---

## 📝 Field Definitions

### **Cow ID Format:**
- Pattern: `GR###` (e.g., GR001, GR002, GR003)
- Type: String
- Used as: Firebase key

### **History Point ID:**
- Pattern: `pt_#` (e.g., pt_1, pt_2, pt_3)
- Type: String
- Used as: Firebase key for each sensor reading

### **Sensor Data Fields:**

| Field | Type | Unit | Description | Example |
|-------|------|------|-------------|---------|
| `AcX` | Number | g | Accelerometer X-axis | 0.2 |
| `AcY` | Number | g | Accelerometer Y-axis | 0.1 |
| `AcZ` | Number | g | Accelerometer Z-axis (gravity) | 9.7 |
| `GyX` | Number | °/s | Gyroscope X-axis | 3000 |
| `GyY` | Number | °/s | Gyroscope Y-axis | 2600 |
| `GyZ` | Number | °/s | Gyroscope Z-axis | 2200 |
| `DS18B20_Temp` | Number | °C | Body temperature (DS18B20 sensor) | 38.4 |
| `MPU_Temp` | Number | °C | MPU sensor temperature | 34.5 |
| `timestamp` | Number | seconds | Unix timestamp (seconds, not ms!) | 1704067200 |

---

## 🚀 Quick Setup: Import Sample Data

### Method 1: Firebase Console (Easiest)

1. Go to Firebase Console → Realtime Database
2. Click on "Data" tab
3. Click the **⋮** (three dots) menu
4. Select "Import JSON"
5. Upload this file:

**sample-data.json:**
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
        },
        "pt_2": {
          "AcX": 0.3,
          "AcY": 0.2,
          "AcZ": 9.8,
          "GyX": 3200,
          "GyY": 2800,
          "GyZ": 2400,
          "DS18B20_Temp": 38.6,
          "MPU_Temp": 34.7,
          "timestamp": 1704067500
        },
        "pt_3": {
          "AcX": 0.25,
          "AcY": 0.15,
          "AcZ": 9.75,
          "GyX": 3100,
          "GyY": 2700,
          "GyZ": 2300,
          "DS18B20_Temp": 38.5,
          "MPU_Temp": 34.6,
          "timestamp": 1704067800
        }
      }
    },
    "GR002": {
      "history": {
        "pt_1": {
          "AcX": 0.22,
          "AcY": 0.12,
          "AcZ": 9.72,
          "GyX": 3050,
          "GyY": 2650,
          "GyZ": 2250,
          "DS18B20_Temp": 39.2,
          "MPU_Temp": 35.1,
          "timestamp": 1704067200
        },
        "pt_2": {
          "AcX": 0.28,
          "AcY": 0.18,
          "AcZ": 9.78,
          "GyX": 3150,
          "GyY": 2750,
          "GyZ": 2350,
          "DS18B20_Temp": 39.4,
          "MPU_Temp": 35.3,
          "timestamp": 1704067500
        }
      }
    },
    "GR003": {
      "history": {
        "pt_1": {
          "AcX": 0.18,
          "AcY": 0.08,
          "AcZ": 9.68,
          "GyX": 2950,
          "GyY": 2550,
          "GyZ": 2150,
          "DS18B20_Temp": 37.9,
          "MPU_Temp": 34.2,
          "timestamp": 1704067200
        },
        "pt_2": {
          "AcX": 0.24,
          "AcY": 0.14,
          "AcZ": 9.74,
          "GyX": 3000,
          "GyY": 2600,
          "GyZ": 2200,
          "DS18B20_Temp": 38.1,
          "MPU_Temp": 34.4,
          "timestamp": 1704067500
        }
      }
    }
  }
}
```

### Method 2: Using Firebase REST API

```bash
# Using curl (Windows PowerShell)
curl -X PUT `
  -d '{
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
  }' `
  'https://gaurakshak-9a785-default-rtdb.firebaseio.com/.json'
```

---

## 🔧 Switch Your App to Use Firebase

### Step 1: Update .env File

**Current:**
```
VITE_USE_MOCK_DATA=true
```

**Change to:**
```
VITE_USE_MOCK_DATA=false
```

### Step 2: Restart Server

```bash
# Stop server (Ctrl+C)
# Start again
npm run dev
```

### Step 3: Verify Connection

1. Open app: http://localhost:8080
2. Login with admin account
3. Go to Settings page
4. Check "Firebase Configuration" section
5. Click "Test Connection"
6. Should show: ✅ Connected

---

## 📡 How Your App Reads Firebase Data

### Code Flow:

**File: `src/pages/DashboardPage.tsx`**

```typescript
// When VITE_USE_MOCK_DATA=false
const cowsRef = ref(database, 'cows');

onValue(cowsRef, (snapshot) => {
  const data = snapshot.val();
  // data = {
  //   GR001: { history: {...} },
  //   GR002: { history: {...} },
  //   ...
  // }
  
  // Process each cow
  Object.keys(data).forEach(cowId => {
    const cowHistory = data[cowId].history;
    // Process sensor readings...
  });
});
```

### What Your App Expects:

1. **Root path:** `/cows`
2. **Cow IDs:** Any string (GR001, GR002, etc.)
3. **History object:** Contains sensor readings
4. **Point IDs:** Any string (pt_1, pt_2, etc.)
5. **Sensor fields:** All 9 fields (AcX, AcY, AcZ, GyX, GyY, GyZ, DS18B20_Temp, MPU_Temp, timestamp)

---

## 🎯 Data Requirements

### Minimum Data for App to Work:

- **At least 1 cow** (e.g., GR001)
- **At least 1 history point** (e.g., pt_1)
- **All 9 sensor fields** in each point
- **Valid timestamp** (Unix seconds)

### Recommended Data:

- **3-5 cows** for testing
- **20-30 history points** per cow (for charts)
- **Recent timestamps** (last 24 hours)
- **Varied sensor values** (to test alerts)

---

## 🧪 Test Data Generator

Want to generate realistic test data? Use this script:

**generate-test-data.js:**
```javascript
const generateTestData = () => {
  const cows = {};
  const cowIds = ['GR001', 'GR002', 'GR003', 'GR004', 'GR005'];
  const now = Math.floor(Date.now() / 1000);
  
  cowIds.forEach(cowId => {
    cows[cowId] = { history: {} };
    
    // Generate 24 data points (last 2 hours, 5-min intervals)
    for (let i = 0; i < 24; i++) {
      const timestamp = now - (23 - i) * 300; // 5 minutes = 300 seconds
      const wave = Math.sin(i / 3); // Sine wave for variation
      
      cows[cowId].history[`pt_${i + 1}`] = {
        AcX: parseFloat((0.2 + wave * 0.1).toFixed(3)),
        AcY: parseFloat((0.1 + wave * 0.08).toFixed(3)),
        AcZ: parseFloat((9.7 + wave * 0.15).toFixed(3)),
        GyX: Math.round(3000 + wave * 500 + i * 20),
        GyY: Math.round(2600 + wave * 400 + i * 15),
        GyZ: Math.round(2200 + wave * 300 + i * 10),
        DS18B20_Temp: parseFloat((38.2 + wave * 0.8 + Math.random() * 0.3).toFixed(2)),
        MPU_Temp: parseFloat((34.5 + wave * 0.4).toFixed(2)),
        timestamp: timestamp
      };
    }
  });
  
  return { cows };
};

console.log(JSON.stringify(generateTestData(), null, 2));
```

Run in Node.js:
```bash
node generate-test-data.js > firebase-data.json
```

Then import `firebase-data.json` to Firebase Console!

---

## 🔒 Security Rules (Production)

When you're ready for production, update Firebase Rules:

```json
{
  "rules": {
    "cows": {
      ".read": true,
      "$cowId": {
        ".validate": "newData.hasChildren(['history'])",
        "history": {
          "$pointId": {
            ".validate": "newData.hasChildren(['AcX', 'AcY', 'AcZ', 'GyX', 'GyY', 'GyZ', 'DS18B20_Temp', 'MPU_Temp', 'timestamp'])",
            "AcX": {
              ".validate": "newData.isNumber()"
            },
            "AcY": {
              ".validate": "newData.isNumber()"
            },
            "AcZ": {
              ".validate": "newData.isNumber()"
            },
            "GyX": {
              ".validate": "newData.isNumber()"
            },
            "GyY": {
              ".validate": "newData.isNumber()"
            },
            "GyZ": {
              ".validate": "newData.isNumber()"
            },
            "DS18B20_Temp": {
              ".validate": "newData.isNumber() && newData.val() >= 30 && newData.val() <= 45"
            },
            "MPU_Temp": {
              ".validate": "newData.isNumber()"
            },
            "timestamp": {
              ".validate": "newData.isNumber() && newData.val() <= now"
            },
            "$other": {
              ".validate": false
            }
          }
        },
        ".write": "auth != null"
      }
    }
  }
}
```

---

## 📊 Database Indexes (Optional - For Performance)

If you have many data points, add indexes:

**Firebase Console → Realtime Database → Rules:**

```json
{
  "rules": {
    "cows": {
      "$cowId": {
        "history": {
          ".indexOn": ["timestamp"]
        }
      }
    }
  }
}
```

---

## ✅ Verification Checklist

- [ ] Firebase project exists: `gaurakshak-9a785`
- [ ] Realtime Database is enabled
- [ ] Database rules allow read/write
- [ ] Sample data imported (at least 1 cow)
- [ ] `.env` file has `VITE_USE_MOCK_DATA=false`
- [ ] Server restarted after .env change
- [ ] App shows "Connected" in Settings
- [ ] Dashboard displays cow data
- [ ] Charts show sensor readings

---

## 🐛 Troubleshooting

### Issue: "Permission Denied"
**Solution:** Check Firebase Rules, ensure `.read` and `.write` are `true`

### Issue: "No data showing"
**Solution:** 
1. Check Firebase Console → Data tab
2. Verify data structure matches schema
3. Check browser console for errors

### Issue: "Connection failed"
**Solution:**
1. Verify internet connection
2. Check Firebase project is active
3. Verify API key in `firebase.ts`

### Issue: "CORS error"
**Solution:** Firebase Realtime Database doesn't have CORS issues. Check if you're using correct database URL.

---

## 📞 Support

- Firebase Console: https://console.firebase.google.com
- Firebase Docs: https://firebase.google.com/docs/database
- Your Project: https://console.firebase.google.com/project/gaurakshak-9a785

---

**Setup Complete!** 🎉

Your app is now ready to connect to Firebase Realtime Database!
