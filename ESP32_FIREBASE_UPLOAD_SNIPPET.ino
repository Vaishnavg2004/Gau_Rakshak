#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>

// Replace these with your own values.
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* FIREBASE_DB_URL = "https://gaurakshak-9a785-default-rtdb.firebaseio.com";
const char* COW_ID = "GR001";

// Keep this aligned with your MFCC feature size.
static const int MFCC_COUNT = 40;

float mfccFeatures[MFCC_COUNT] = {0};
int16_t AcX = 0;
int16_t AcY = 0;
int16_t AcZ = 0;
int16_t GyX = 0;
int16_t GyY = 0;
int16_t GyZ = 0;
float mpuTemp = 0.0f;
float dsTemp = 0.0f;

static String buildFirebaseHistoryUrl() {
  return String(FIREBASE_DB_URL) + "/cows/" + COW_ID + "/history.json";
}

static unsigned long currentUnixTime() {
  time_t now = time(nullptr);
  if (now > 1700000000) {
    return static_cast<unsigned long>(now);
  }

  // Fallback only if NTP is not available yet.
  return 1700000000UL + (millis() / 1000UL);
}

static bool connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");

  unsigned long started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi connected. IP: ");
    Serial.println(WiFi.localIP());
    return true;
  }

  Serial.println("WiFi connection failed.");
  return false;
}

static void syncTime() {
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  Serial.print("Syncing time");

  unsigned long started = millis();
  while (time(nullptr) < 1700000000 && millis() - started < 15000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  Serial.print("Unix time: ");
  Serial.println(currentUnixTime());
}

static void postSensorDataToFirebase() {
  Serial.println("\n===== SENSOR DATA =====");
  Serial.println("\n--- MFCC (first 10) ---");

  for (int i = 0; i < 10 && i < MFCC_COUNT; i++) {
    Serial.print(mfccFeatures[i], 2);
    Serial.print(i == 9 ? "\n" : ", ");
  }

  Serial.printf("\nAcc: X=%d Y=%d Z=%d\n", AcX, AcY, AcZ);
  Serial.printf("Gyro: X=%d Y=%d Z=%d\n", GyX, GyY, GyZ);
  Serial.printf("MPU Temp: %.2f C\n", mpuTemp);
  Serial.printf("DS18B20 Temp: %.2f C\n", dsTemp);
  Serial.println("========================\n");

  StaticJsonDocument<4096> doc;
  JsonArray arr = doc.createNestedArray("mfcc_features");
  for (int i = 0; i < MFCC_COUNT; i++) {
    arr.add(mfccFeatures[i]);
  }

  doc["AcX"] = AcX;
  doc["AcY"] = AcY;
  doc["AcZ"] = AcZ;
  doc["GyX"] = GyX;
  doc["GyY"] = GyY;
  doc["GyZ"] = GyZ;
  doc["MPU_Temp"] = mpuTemp;
  doc["DS18B20_Temp"] = dsTemp;
  doc["timestamp"] = currentUnixTime();

  String json;
  serializeJson(doc, json);

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Firebase upload skipped: WiFi not connected.");
    return;
  }

  HTTPClient http;
  const String firebaseUrl = buildFirebaseHistoryUrl();
  http.begin(firebaseUrl);
  http.addHeader("Content-Type", "application/json");

  const int httpCode = http.POST(json);
  Serial.printf("Firebase POST -> HTTP %d\n", httpCode);

  if (httpCode > 0) {
    const String response = http.getString();
    Serial.println("Firebase response:");
    Serial.println(response);
  } else {
    Serial.printf("POST failed: %s\n", http.errorToString(httpCode).c_str());
  }

  http.end();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  if (connectWiFi()) {
    syncTime();
  }
}

void loop() {
  // Replace this block with your real sensor reads.
  AcX = 200;
  AcY = 100;
  AcZ = 9700;
  GyX = 3000;
  GyY = 2600;
  GyZ = 2200;
  mpuTemp = 34.5f;
  dsTemp = 38.4f;

  for (int i = 0; i < MFCC_COUNT; i++) {
    mfccFeatures[i] = 0.1f * i;
  }

  postSensorDataToFirebase();
  delay(5000);
}
