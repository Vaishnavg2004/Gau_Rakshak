# Gau-Rakshak Project - Complete Analysis Report

## 📊 Executive Summary

**Project Type:** Real-time Cow Health Monitoring Dashboard  
**Tech Stack:** React 18 + TypeScript, Vite, Firebase Realtime Database, Tailwind CSS  
**Authentication:** Custom Local Storage-based Auth System  
**Data Storage:** Dual Mode - Firebase Realtime Database + Browser LocalStorage  
**Current Mode:** Mock Data Mode (VITE_USE_MOCK_DATA=true)

---

## 🔐 Authentication System Analysis

### How Authentication Works

Your project uses a **custom, client-side authentication system** that stores user credentials in the browser's localStorage. This is NOT Firebase Authentication.

#### Storage Locations:
1. **User Database:** `localStorage['gr_auth_users']` - Stores all registered users
2. **Active Session:** `localStorage['gr_auth_session']` - Stores currently logged-in user

#### Default Admin Account:
```javascript
Email: admin@gaurakshak.com
Password: Admin@123
Role: admin
```

### Sign Up Process (Even When Offline!)

**File:** `src/lib/auth.tsx`

When you create a new account:

1. **User fills signup form** (name, email, password, role)
2. **System reads existing users** from `localStorage['gr_auth_users']`
3. **Email validation** - Checks if email already exists (case-insensitive)
4. **If email is unique:**
   - Creates new user object: `{ name, email, password, role }`
   - Adds to users array
   - Saves updated array to `localStorage['gr_auth_users']`
   - Creates session object: `{ name, email, role }` (no password)
   - Saves session to `localStorage['gr_auth_session']`
   - User is automatically logged in
5. **Returns:** `{ ok: true, message: 'Account created successfully.' }`

**Why It Works Offline:**
- No server/network calls
- Everything stored in browser's localStorage
- Data persists until you clear browser data
- Each browser has its own separate user database

### Sign In Process

**File:** `src/lib/auth.tsx`

1. **User enters credentials** (email, password, role)
2. **System reads users** from `localStorage['gr_auth_users']`
3. **Validates:**
   - Email exists (case-insensitive)
   - Password matches exactly
   - Role matches the registered role
4. **If valid:**
   - Creates session: `{ name, email, role }`
   - Saves to `localStorage['gr_auth_session']`
   - User is logged in
5. **Returns:** `{ ok: true, message: 'Welcome back.' }`

### Role-Based Access Control

**File:** `src/App.tsx`

- **Admin Role:** Full access including Settings page
- **User Role:** Access to Dashboard, Cows, Reports, AI Assistant (Settings blocked)

```typescript
// Settings page is protected
<Route path="/settings" element={
  user.role === "admin" ? <SettingsPage /> : <AdminOnly />
} />
```

---

## 💾 Data Storage Architecture

### Dual Storage System

Your application uses **TWO separate storage systems**:

#### 1. Firebase Realtime Database (Primary - When Online)
**File:** `src/lib/firebase.ts`

**Configuration:**
```javascript
Project ID: gaurakshak-9a785
Database URL: https://gaurakshak-9a785-default-rtdb.firebaseio.com
API Key: AIzaSyCDId8q8A4KgeyUOvnEk2sxDJLM8GflQ_0
```

**Database Structure:**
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
          "timestamp": 1234567890
        },
        "pt_2": { ... }
      }
    },
    "GR002": { ... },
    "GR003": { ... }
  }
}
```

#### 2. Browser LocalStorage (Secondary - Always Available)

**Storage Keys:**

| Key | Purpose | Data Type |
|-----|---------|-----------|
| `gr_auth_users` | All registered users | Array of user objects |
| `gr_auth_session` | Current logged-in user | User session object |
| `cowNames` | Custom names for cows | Object mapping cow IDs to names |
| `appSettings` | Application settings | Settings object |

**Example Data:**
```javascript
// gr_auth_users
[
  {
    "name": "Farm Admin",
    "email": "admin@gaurakshak.com",
    "password": "Admin@123",
    "role": "admin"
  },
  {
    "name": "John Doe",
    "email": "john@example.com",
    "password": "password123",
    "role": "user"
  }
]

// gr_auth_session
{
  "name": "Farm Admin",
  "email": "admin@gaurakshak.com",
  "role": "admin"
}

// cowNames
{
  "GR001": "Bella",
  "GR002": "Daisy",
  "GR003": "Molly"
}

// appSettings
{
  "tempAlertEnabled": true,
  "tempThreshold": 39.0,
  "activityAlertEnabled": true,
  "activityThresholdLow": 5000,
  "activityThresholdHigh": 15000,
  "firebaseApiKey": "...",
  "firebaseDatabaseURL": "...",
  "firebaseProjectId": "...",
  "firebaseAuthDomain": "..."
}
```

---

## 🔄 Data Flow Architecture

### Current Mode: Mock Data (Offline Mode)

**Environment Variable:** `VITE_USE_MOCK_DATA=true` (in `.env` file)

**File:** `src/lib/mockData.ts`

When mock mode is enabled:
- Firebase is NOT used
- Data comes from `mockCowsRealtime` object
- Contains 3 mock cows: GR001, GR002, GR003
- Each has 24 data points (5-minute intervals)
- Simulates real sensor data with sine wave patterns

### Data Flow Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                     USER AUTHENTICATION                      │
│                                                              │
│  Sign Up/Sign In → auth.tsx → localStorage['gr_auth_*']    │
│                                                              │
└─────────────────────────────────────────────────────────────┘
                              ↓
┌─────────────────────────────────────────────────────────────┐
│                    APPLICATION PAGES                         │
│                                                              │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐     │
│  │  Dashboard   │  │   Cows Page  │  │ Reports Page │     │
│  │    Page      │  │              │  │              │     │
│  └──────────────┘  └──────────────┘  └──────────────┘     │
│         ↓                  ↓                  ↓             │
└─────────────────────────────────────────────────────────────┘
                              ↓
┌─────────────────────────────────────────────────────────────┐
│                    DATA SOURCE SWITCH                        │
│                                                              │
│  if (VITE_USE_MOCK_DATA === 'true')                        │
│    → Use mockCowsRealtime (mockData.ts)                    │
│  else                                                        │
│    → Use Firebase Realtime Database                         │
│                                                              │
└─────────────────────────────────────────────────────────────┘
                              ↓
┌─────────────────────────────────────────────────────────────┐
│                    DATA PROCESSING                           │
│                                                              │
│  1. Read cow sensor data (temp, accel, gyro)               │
│  2. Calculate activity levels                               │
│  3. Determine health status                                 │
│  4. Generate alerts                                         │
│  5. Prepare chart data                                      │
│                                                              │
└─────────────────────────────────────────────────────────────┘
                              ↓
┌─────────────────────────────────────────────────────────────┐
│                    UI RENDERING                              │
│                                                              │
│  • Statistics Cards (Total, Healthy, Alerts)               │
│  • Cow List with Health Badges                             │
│  • Temperature Charts (Recharts)                            │
│  • Activity Charts (Recharts)                               │
│  • 3D Cow Visualization                                     │
│  • Alert Toasts                                             │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Detailed Page-by-Page Data Flow

#### 1. Dashboard Page (`DashboardPage.tsx`)

**Data Sources:**
- Mock: `mockCowsRealtime` object
- Live: Firebase `cows/` reference

**Process:**
1. **Load cow names** from `localStorage['cowNames']`
2. **Fetch sensor data** (mock or Firebase)
3. **For each cow:**
   - Get latest sensor readings
   - Calculate temperature average
   - Calculate activity (accelerometer + gyroscope magnitude)
   - Determine health status:
     - Healthy: temp < 39°C AND activity 5000-15000
     - Warning: temp 38-39°C OR activity outside range
     - Critical: temp > 39°C OR activity > 15000
4. **Generate alerts** for abnormal readings
5. **Prepare chart data** (last 20 data points)
6. **Update statistics:**
   - Total cows count
   - Healthy cows count
   - Active alerts count

**Real-time Updates:**
```typescript
// Firebase listener (when not using mock data)
const cowsRef = ref(database, 'cows');
onValue(cowsRef, (snapshot) => {
  // Automatically updates when Firebase data changes
  const data = snapshot.val();
  // Process and update UI
});
```

#### 2. Cows Page (`CowsPage.tsx`)

**Features:**
- Grid view of all cows
- Detailed individual cow view
- Edit cow names (stored in localStorage)
- 3D cow visualization
- Temperature and activity history charts

**Data Flow:**
1. **List View:**
   - Fetch all cows data
   - Display cards with health status
   - Search/filter functionality

2. **Detail View (when cow selected):**
   - Load specific cow's history
   - Generate temperature chart (last 20 points)
   - Generate activity chart (accelerometer + gyroscope)
   - Display 3D visualization with sensor data
   - Show real-time sensor readings

3. **Name Management:**
   - Edit cow name → Save to `localStorage['cowNames']`
   - Names persist across sessions
   - Used throughout the app for display

#### 3. Reports Page (`ReportsPage.tsx`)

**Data Flow:**
1. **Load all historical data** (mock or Firebase)
2. **Generate reports** for:
   - High temperature alerts (> 39°C)
   - Elevated temperature warnings (> 38.5°C)
   - High activity alerts (> 15000)
   - Low activity alerts (< 5000)
3. **Calculate statistics:**
   - Total cows monitored
   - Average health score (% healthy)
   - Critical alerts count
4. **Export functionality:**
   - CSV: Download sensor data as spreadsheet
   - PDF: Generate printable report

#### 4. Settings Page (`SettingsPage.tsx`)

**Stored in:** `localStorage['appSettings']`

**Configurable Settings:**

1. **Alert Thresholds:**
   - Temperature threshold (default: 39.0°C)
   - Activity low threshold (default: 5000)
   - Activity high threshold (default: 15000)
   - Enable/disable alerts

2. **Firebase Configuration:**
   - API Key
   - Auth Domain
   - Database URL
   - Project ID
   - Connection test functionality

**Data Flow:**
1. Load settings from localStorage on mount
2. User modifies settings
3. Click "Save Settings"
4. Save to `localStorage['appSettings']`
5. Settings apply immediately (no page reload needed)

---

## 📡 Sensor Data Structure

### Raw Sensor Data Point

```typescript
interface SensorDataPoint {
  AcX: number;        // Accelerometer X-axis
  AcY: number;        // Accelerometer Y-axis
  AcZ: number;        // Accelerometer Z-axis (gravity ~9.8)
  GyX: number;        // Gyroscope X-axis
  GyY: number;        // Gyroscope Y-axis
  GyZ: number;        // Gyroscope Z-axis
  DS18B20_Temp: number;  // Body temperature (°C)
  MPU_Temp: number;      // Sensor temperature (°C)
  timestamp: number;     // Unix timestamp (seconds)
}
```

### Activity Calculation

```typescript
// Calculate accelerometer magnitude
const accelMagnitude = Math.sqrt(
  AcX ** 2 + AcY ** 2 + AcZ ** 2
);

// Calculate gyroscope magnitude
const gyroMagnitude = Math.sqrt(
  GyX ** 2 + GyY ** 2 + GyZ ** 2
);

// Combined activity level
const activity = (accelMagnitude + gyroMagnitude) / 2;
```

### Health Status Determination

```typescript
let health: 'healthy' | 'warning' | 'critical';

if (temperature > 39 || activity > 15000) {
  health = 'critical';
} else if (temperature > 38 || activity < 5000) {
  health = 'warning';
} else {
  health = 'healthy';
}
```

---

## 🚨 Alert System

**File:** `src/components/AlertToast.tsx`

### Alert Types

1. **Temperature Alerts:**
   - Critical: temp > 39°C
   - Warning: temp > 38.5°C

2. **Activity Alerts:**
   - High Activity: activity > 15000
   - Low Activity: activity < 5000

### Alert Flow

```typescript
interface AlertItem {
  id: string;
  type: 'temperature' | 'activity';
  cowId: string;
  cowName: string;
  value: number;
  message: string;
  severity: 'critical' | 'warning';
  timestamp: Date;
}
```

**Process:**
1. Dashboard monitors all cows
2. Detects abnormal readings
3. Creates alert objects
4. `useAlertSystem` hook displays toast notifications
5. Alerts shown in real-time as data updates

---

## 🔧 How to Switch Between Mock and Live Data

### Current Setup (Mock Mode)

**File:** `.env`
```
VITE_USE_MOCK_DATA=true
```

### To Use Live Firebase Data

1. **Update `.env` file:**
```
VITE_USE_MOCK_DATA=false
```

2. **Ensure Firebase is configured** in `src/lib/firebase.ts`

3. **Restart development server:**
```bash
npm run dev
```

4. **Data will now come from Firebase Realtime Database**

### Mock Data vs Live Data

| Feature | Mock Data | Live Firebase |
|---------|-----------|---------------|
| Network Required | ❌ No | ✅ Yes |
| Real-time Updates | ❌ Static | ✅ Yes |
| Data Persistence | ❌ In-memory | ✅ Cloud |
| Multiple Users | ❌ No sync | ✅ Synced |
| Sensor Integration | ❌ Simulated | ✅ Real sensors |

---

## 📂 Complete File Structure

```
Gau-Rakshak/
├── src/
│   ├── lib/
│   │   ├── auth.tsx              ← Authentication logic
│   │   ├── firebase.ts           ← Firebase configuration
│   │   ├── mockData.ts           ← Mock sensor data
│   │   └── utils.ts              ← Utility functions
│   │
│   ├── pages/
│   │   ├── AuthPage.tsx          ← Login/Signup UI
│   │   ├── DashboardPage.tsx     ← Main dashboard
│   │   ├── CowsPage.tsx          ← Cow inventory
│   │   ├── ReportsPage.tsx       ← Reports & analytics
│   │   ├── SettingsPage.tsx      ← Settings (admin only)
│   │   └── AIAssistantPage.tsx   ← AI assistant
│   │
│   ├── components/
│   │   ├── Sidebar.tsx           ← Navigation sidebar
│   │   ├── Topbar.tsx            ← Top navigation
│   │   ├── AlertToast.tsx        ← Alert system
│   │   ├── Cow3DViewer.tsx       ← 3D visualization
│   │   ├── charts/
│   │   │   ├── TempChart.tsx     ← Temperature chart
│   │   │   └── ActivityChart.tsx ← Activity chart
│   │   └── ui/                   ← shadcn components
│   │
│   ├── App.tsx                   ← Main app component
│   └── main.tsx                  ← Entry point
│
├── .env                          ← Environment variables
├── package.json                  ← Dependencies
└── vite.config.ts                ← Vite configuration
```

---

## 🔑 Key Insights

### Why Signup Works Offline

1. **No Server Dependency:** Authentication is 100% client-side
2. **LocalStorage API:** Browser's built-in storage (5-10MB limit)
3. **Synchronous Operations:** No network calls, instant response
4. **Per-Browser Storage:** Each browser has separate user database

### Security Considerations

⚠️ **Important:** This authentication system is for **demonstration/development only**

**Current Limitations:**
- Passwords stored in plain text in localStorage
- No encryption
- No server-side validation
- Anyone with browser access can view/modify data
- No password recovery mechanism
- No session expiration

**For Production, You Should:**
- Use Firebase Authentication or similar service
- Hash passwords (bcrypt, argon2)
- Implement JWT tokens
- Add server-side validation
- Use HTTPS
- Implement rate limiting
- Add 2FA support

### Data Persistence

**What Persists:**
- User accounts (localStorage)
- Active session (localStorage)
- Cow names (localStorage)
- App settings (localStorage)
- Firebase data (cloud, if using live mode)

**What Doesn't Persist:**
- Mock data (regenerated on each load)
- In-memory state (lost on page refresh)
- Alerts (regenerated from current data)

---

## 🚀 Getting Started Guide

### 1. Install Dependencies
```bash
npm install
```

### 2. Start Development Server
```bash
npm run dev
```

### 3. Access Application
```
http://localhost:8080
```

### 4. Login
```
Email: admin@gaurakshak.com
Password: Admin@123
Role: Admin
```

### 5. Create New Account
- Click "Sign Up" tab
- Enter name, email, password
- Select role (Admin or User)
- Click "Create Account"
- Account saved to localStorage
- Automatically logged in

---

## 📊 Data Flow Summary

```
┌─────────────────────────────────────────────────────────┐
│                    USER ACTIONS                          │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│              AUTHENTICATION (auth.tsx)                   │
│  • Sign Up → localStorage['gr_auth_users']             │
│  • Sign In → localStorage['gr_auth_session']           │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│              DATA SOURCE SELECTION                       │
│  • Mock Mode → mockData.ts                             │
│  • Live Mode → Firebase Realtime Database              │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│              DATA PROCESSING                             │
│  • Read sensor data (temp, accel, gyro)                │
│  • Calculate activity levels                            │
│  • Determine health status                              │
│  • Generate alerts                                      │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│              UI RENDERING                                │
│  • Dashboard with stats and charts                      │
│  • Cow inventory with details                           │
│  • Reports and analytics                                │
│  • Real-time alerts                                     │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│              PERSISTENT STORAGE                          │
│  • localStorage['cowNames'] - Custom names             │
│  • localStorage['appSettings'] - Configuration         │
│  • Firebase - Sensor data (if live mode)               │
└─────────────────────────────────────────────────────────┘
```

---

## 🎯 Conclusion

Your Gau-Rakshak project is a sophisticated cattle monitoring system with:

1. **Dual-mode operation:** Mock data for development, Firebase for production
2. **Client-side authentication:** LocalStorage-based user management
3. **Real-time monitoring:** Live sensor data processing and alerts
4. **Comprehensive UI:** Dashboard, inventory, reports, and settings
5. **Offline capability:** Works without internet (in mock mode)
6. **Role-based access:** Admin and User roles with different permissions

The authentication works offline because it's entirely browser-based using localStorage, not requiring any server or network connection. This makes it perfect for development and testing, but should be replaced with proper authentication (like Firebase Auth) for production use.

---

**Report Generated:** $(date)  
**Project Version:** Based on current codebase analysis  
**Analysis Tool:** Amazon Q Developer
