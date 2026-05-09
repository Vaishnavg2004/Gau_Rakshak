#include <Wire.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <driver/i2s.h>
#include <math.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <time.h>

// ---------------- WIFI ----------------
const char* ssid = "One+";
const char* password = "00000000";

// ------------- FIREBASE CONFIG -----------
const char* firebaseBaseURL = "https://gaurakshak-9a785-default-rtdb.firebaseio.com";
const char* cowId = "GR001";

// ------------- I2S PINS (INMP441) ---------------
#define I2S_WS   15
#define I2S_SD   32
#define I2S_SCK  14

// ----------- AUDIO CONFIG -------------
#define SAMPLE_RATE 16000
#define NUM_SAMPLES 512
#define MFCC_COUNT  40

int32_t i2s_raw[NUM_SAMPLES];
float pcmSamples[NUM_SAMPLES];
float mfccFeatures[MFCC_COUNT];

// ========== MPU6050 =============
const int MPU_ADDR = 0x68;

// ========== DS18B20 SETUP =========
#define ONE_WIRE_BUS 4
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

static String buildFirebaseHistoryUrl() {
  return String(firebaseBaseURL) + "/cows/" + cowId + "/history.json";
}

static unsigned long getUnixTimestamp() {
  time_t now = time(nullptr);
  if (now > 1700000000) {
    return static_cast<unsigned long>(now);
  }

  // Fallback if NTP sync fails.
  return 1700000000UL + (millis() / 1000UL);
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

  Serial.print("Unix timestamp: ");
  Serial.println(getUnixTimestamp());
}

// --------------------- I2S INIT ---------------------
void i2sInit() {
  i2s_config_t cfg = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 256,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
  };

  i2s_pin_config_t pins = {
    .bck_io_num = I2S_SCK,
    .ws_io_num = I2S_WS,
    .data_out_num = -1,
    .data_in_num = I2S_SD
  };

  i2s_driver_install(I2S_NUM_0, &cfg, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pins);
}

// ----------------- SIMPLE MFCC -----------------
void computeMFCC(float* x) {
  for (int i = 0; i < MFCC_COUNT; i++) {
    float sum = 0;
    for (int j = 0; j < NUM_SAMPLES; j++) {
      sum += x[j] * cos((M_PI / NUM_SAMPLES) * (j + 0.5f) * i);
    }
    mfccFeatures[i] = sum / NUM_SAMPLES;
  }
}

// -------------------- SETUP ---------------------
void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin();
  sensors.begin();

  // Wake MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  // WiFi
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nWiFi Connected Successfully!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  syncTime();

  // Initialize I2S mic
  i2sInit();
}

// ------------------------ LOOP ------------------------
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected. Reconnecting...");
    WiFi.disconnect();
    WiFi.begin(ssid, password);

    int retryCount = 0;
    while (WiFi.status() != WL_CONNECTED && retryCount < 20) {
      delay(500);
      Serial.print(".");
      retryCount++;
    }
    Serial.println();
  }

  // -------------------------------------------------
  // READ INMP441 (MFCC)
  // -------------------------------------------------
  size_t bytesRead = 0;
  esp_err_t result = i2s_read(I2S_NUM_0, i2s_raw, sizeof(i2s_raw), &bytesRead, portMAX_DELAY);

  if (result != ESP_OK) {
    Serial.println("I2S Read Failed");
    delay(1000);
    return;
  }

  for (int i = 0; i < NUM_SAMPLES; i++) {
    pcmSamples[i] = (float)(i2s_raw[i] >> 14);
  }

  computeMFCC(pcmSamples);

  // -------------------------------------------------
  // READ MPU6050
  // -------------------------------------------------
  int16_t AcX, AcY, AcZ, Tmp, GyX, GyY, GyZ;
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14, (bool)true);

  if (Wire.available() >= 14) {
    AcX = Wire.read() << 8 | Wire.read();
    AcY = Wire.read() << 8 | Wire.read();
    AcZ = Wire.read() << 8 | Wire.read();
    Tmp = Wire.read() << 8 | Wire.read();
    GyX = Wire.read() << 8 | Wire.read();
    GyY = Wire.read() << 8 | Wire.read();
    GyZ = Wire.read() << 8 | Wire.read();
  } else {
    Serial.println("MPU6050 Read Failed");
    delay(1000);
    return;
  }

  float mpuTemp = Tmp / 340.0f + 36.53f;

  // -------------------------------------------------
  // READ DS18B20
  // -------------------------------------------------
  sensors.requestTemperatures();
  float dsTemp = sensors.getTempCByIndex(0);

  // -------------------------------------------------
  // PRINT ALL SENSOR DATA TO SERIAL
  // -------------------------------------------------
  Serial.println("\n===== SENSOR DATA =====");
  Serial.println("\n--- MFCC (first 10) ---");
  for (int i = 0; i < 10; i++) {
    Serial.print(mfccFeatures[i], 2);
    Serial.print(i == 9 ? "\n" : ", ");
  }

  Serial.printf("\nAcc: X=%d Y=%d Z=%d\n", AcX, AcY, AcZ);
  Serial.printf("Gyro: X=%d Y=%d Z=%d\n", GyX, GyY, GyZ);
  Serial.printf("MPU Temp: %.2f C\n", mpuTemp);
  Serial.printf("DS18B20 Temp: %.2f C\n", dsTemp);
  Serial.println("========================\n");

  // -------------------------------------------------
  // BUILD JSON FOR FIREBASE
  // -------------------------------------------------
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
  doc["timestamp"] = getUnixTimestamp();

  String jsonData;
  serializeJson(doc, jsonData);

  Serial.println("Sending JSON to Firebase:");
  Serial.println(jsonData);

  // -------------------------------------------------
  // SEND JSON TO FIREBASE (POST)
  // -------------------------------------------------
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    const String firebaseURL = buildFirebaseHistoryUrl();

    http.begin(firebaseURL);
    http.addHeader("Content-Type", "application/json");

    int httpCode = http.POST(jsonData);
    Serial.print("Firebase Response Code: ");
    Serial.println(httpCode);

    if (httpCode > 0) {
      String response = http.getString();
      Serial.println("Firebase Response:");
      Serial.println(response);
    } else {
      Serial.print("HTTP POST Failed: ");
      Serial.println(http.errorToString(httpCode));
    }

    http.end();
  } else {
    Serial.println("WiFi disconnected. Firebase upload skipped.");
  }

  delay(2500);
}
