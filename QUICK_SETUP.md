# 🚀 Quick Firebase Setup - 3 Steps

## Step 1: Import to Firebase (2 minutes)

1. Go to: https://console.firebase.google.com
2. Open project: **gaurakshak-9a785**
3. Click **Realtime Database** in left menu
4. Click **Create Database** (if not exists)
5. Choose **Test Mode** → Click **Enable**
6. Click **⋮** (three dots) → **Import JSON**
7. Select file: **FIREBASE_IMPORT.json**
8. Click **Import**

✅ Done! You now have 3 cows with sensor data.

---

## Step 2: Go Online (30 seconds)

1. Open file: **`.env`**
2. Change this line:
   ```
   VITE_USE_MOCK_DATA=false
   ```
3. Save file

---

## Step 3: Restart & Test (1 minute)

1. Stop server: Press **Ctrl+C**
2. Start server: 
   ```bash
   npm run dev
   ```
3. Open: http://localhost:8080
4. Login: admin@gaurakshak.com / Admin@123
5. Check Dashboard - you should see 3 cows!

---

## ✅ Verification

Your app is now connected to Firebase if you see:
- 3 cows: GR001, GR002, GR003
- Temperature charts with data
- Real-time updates

---

## 📊 What You Imported

```
/cows
  /GR001 (Healthy - 38.4°C)
    /history
      /pt_1, pt_2, pt_3 (3 sensor readings)
  
  /GR002 (Warning - 39.2°C) 
    /history
      /pt_1, pt_2, pt_3
  
  /GR003 (Healthy - 37.9°C)
    /history
      /pt_1, pt_2, pt_3
```

---

## 🔧 Troubleshooting

**Problem:** "Permission Denied"
**Solution:** Go to Firebase → Database → Rules → Set to:
```json
{
  "rules": {
    ".read": true,
    ".write": true
  }
}
```

**Problem:** "No data showing"
**Solution:** 
1. Check `.env` has `VITE_USE_MOCK_DATA=false`
2. Restart server
3. Clear browser cache (Ctrl+Shift+Delete)

---

## 🎉 You're Live!

Your app is now connected to Firebase Realtime Database!

Next steps:
- Add more cows in Firebase Console
- Connect real sensors (Arduino/ESP32)
- Invite team members
