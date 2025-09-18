/*
  Real-time IoT Air Quality & Health Monitor (ESP32)
  Sensors: PMS5003 (UART), SCD30 (I2C), MAX30102 (I2C), optional CCS811
  Networking: WiFi + MQTT (PubSubClient), JSON (ArduinoJson)

  Notes:
  - Set WIFI_SSID/WIFI_PASS, MQTT_BROKER/MQTT_PORT, and DEVICE_ID.
  - Wire PMS5003 to Serial2 (GPIO16 RX, GPIO17 TX by default) and SCD30/MAX30102 to I2C (GPIO21 SDA, GPIO22 SCL).
  - Replace MAX30102 HR/SpO2 placeholders with your chosen library calls if different.
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include "PMS.h"           // https://github.com/fu-hsi/PMS
#include "SCD30.h"         // Sensirion SCD30 library
#include "SparkFun_MAX3010x.h" // SparkFun MAX3010x (works for MAX30102)
// Optional extras (set feature toggles below)
#include <Adafruit_CCS811.h>
// #include <Adafruit_SSD1306.h>
// #include <Adafruit_GFX.h>

// ---- Feature Toggles ----
#define USE_CCS811 1
#define USE_SSD1306 0

// ---- CONFIG ----
static const char* WIFI_SSID = "YOUR_SSID";
static const char* WIFI_PASS = "YOUR_PASS";

static const char* MQTT_BROKER = "192.168.1.100"; // or hostname
static const uint16_t MQTT_PORT = 1883;
static const char* DEVICE_ID = "esp32-001";

static const unsigned long TELEMETRY_INTERVAL_MS = 2000; // publish every 2s
static const unsigned long SENSOR_READ_INTERVAL_MS = 500; // sensor read cadence
static const unsigned long ALERT_STABLE_MS = 2000; // debounce alerts for stability

// Thresholds for simple anomaly detection
static const float PM25_ALERT = 150.0f; // µg/m3
static const float CO2_ALERT = 1000.0f; // ppm
static const float TVOC_ALERT = 200.0f; // ppb
static const float HR_HIGH = 120.0f;    // bpm
static const float HR_LOW  = 40.0f;     // bpm
static const float SPO2_LOW = 92.0f;    // %

// ---- Globals ----
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
PMS pms(Serial2);
PMS::DATA pmsdata;
SCD30 scd30;
MAX30105 particleSensor;
#if USE_CCS811
Adafruit_CCS811 ccs;
#endif
// #if USE_SSD1306
// static Adafruit_SSD1306 display(128, 64, &Wire, -1);
// #endif

static unsigned long lastTelemetry = 0;
static unsigned long lastSensorRead = 0;
static unsigned long lastAlertTime = 0;
static bool alertActive = false;

struct SensorSnapshot {
  float pm2_5 = 0.0f;
  float pm10 = 0.0f;
  float co2 = 0.0f;
  float tvoc = 0.0f;
  float temp = 0.0f;
  float hum = 0.0f;
  float hr = 0.0f;
  float spo2 = 0.0f;
};

static SensorSnapshot snap;

// ---- Time utilities ----
#include <time.h>
static String getIso8601Timestamp() {
  time_t now;
  time(&now);
  if (now > 1600000000) {
    struct tm timeinfo;
    gmtime_r(&now, &timeinfo);
    char buf[25];
    strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%SZ", &timeinfo);
    return String(buf);
  }
  return String(millis());
}

static void setupWifi() {
  Serial.print("Connecting WiFi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 60) {
    delay(250);
    Serial.print(".");
    attempts++;
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi connected: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi connection failed");
  }
}

static void mqttCallback(char* topic, byte* payload, unsigned int length) {
  (void)payload; (void)length;
  Serial.print("MQTT recv: ");
  Serial.println(topic);
}

static void connectMqtt() {
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  while (!mqtt.connected()) {
    Serial.print("Connecting MQTT...");
    if (mqtt.connect(DEVICE_ID)) {
      Serial.println("connected");
      String cmdTopic = String("devices/") + DEVICE_ID + "/cmd";
      mqtt.subscribe(cmdTopic.c_str());
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqtt.state());
      Serial.println(" try again in 2s");
      delay(2000);
    }
  }
}

static void readPMS() {
  if (pms.read(pmsdata)) {
    snap.pm2_5 = pmsdata.PM_AE_UG_2_5;
    snap.pm10 = pmsdata.PM_AE_UG_10_0;
  }
}

static void readSCD30() {
  if (scd30.dataAvailable()) {
    scd30.readMeasurement();
    float co2 = scd30.getCO2();
    float temp = scd30.getTemperature();
    float hum = scd30.getHumidity();
    if (!isnan(co2)) snap.co2 = co2;
    if (!isnan(temp)) snap.temp = temp;
    if (!isnan(hum)) snap.hum = hum;
  }
}

static void readMAX30102() {
  long irValue = particleSensor.getIR();
  if (irValue > 50000) {
    // Placeholders: replace with your library's HR/SpO2 computation functions if available
    float hr = 0.0f;
    float spo2 = 0.0f;
    // Some SparkFun examples compute HR/SpO2 using algorithms in example code.
    // If you have functions like getHeartRate()/getSpO2(), call them here.
    if (hr > 0.0f) snap.hr = hr;
    if (spo2 > 0.0f) snap.spo2 = spo2;
  }
}

#if USE_CCS811
static void readCCS811() {
  if (ccs.available()) {
    if (!ccs.readData()) {
      // eCO2 and TVOC values available
      // We use TVOC as proxy here; eCO2 could be used if SCD30 not present
      float tv = (float)ccs.getTVOC();
      if (tv >= 0.0f) snap.tvoc = tv;
    }
  }
}
#endif

static bool runAnomalyCheck(String &reason) {
  if (snap.pm2_5 >= PM25_ALERT) { reason = "pm2_5_high"; return true; }
  if (snap.co2   >= CO2_ALERT)  { reason = "co2_high";   return true; }
  if (snap.tvoc  >= TVOC_ALERT) { reason = "tvoc_high";  return true; }
  if (snap.hr >= HR_HIGH || (snap.hr > 0.0f && snap.hr <= HR_LOW)) { reason = "hr_out_of_range"; return true; }
  if (snap.spo2 > 0.0f && snap.spo2 <= SPO2_LOW) { reason = "spo2_low"; return true; }
  return false;
}

static void publishTelemetry() {
  StaticJsonDocument<512> doc;
  doc["device_id"] = DEVICE_ID;
  doc["ts"] = getIso8601Timestamp();
  JsonObject sensors = doc.createNestedObject("sensors");
  sensors["pm2_5"] = snap.pm2_5;
  sensors["pm10"] = snap.pm10;
  sensors["co2"] = snap.co2;
  sensors["tvoc"] = snap.tvoc;
  sensors["temperature"] = snap.temp;
  sensors["humidity"] = snap.hum;
  sensors["hr"] = snap.hr;
  sensors["spo2"] = snap.spo2;
  JsonObject status = doc.createNestedObject("status");
  String reason = "";
  bool anomaly = runAnomalyCheck(reason);
  status["anomaly"] = anomaly;
  status["reason"] = reason;

  char out[512];
  size_t n = serializeJson(doc, out);
  String teleTopic = String("devices/") + DEVICE_ID + "/telemetry";
  mqtt.publish(teleTopic.c_str(), out, n);
  Serial.println("Telemetry published:");
  serializeJsonPretty(doc, Serial);
  Serial.println();

  if (anomaly) {
    if (!alertActive || (millis() - lastAlertTime) > ALERT_STABLE_MS) {
      lastAlertTime = millis();
      alertActive = true;
      StaticJsonDocument<256> ad;
      ad["device_id"] = DEVICE_ID;
      ad["ts"] = getIso8601Timestamp();
      ad["alert_type"] = reason;
      JsonObject s = ad.createNestedObject("sensors");
      s["pm2_5"] = snap.pm2_5;
      s["co2"] = snap.co2;
      s["tvoc"] = snap.tvoc;
      char aout[256];
      size_t an = serializeJson(ad, aout);
      String alertTopic = String("devices/") + DEVICE_ID + "/alerts";
      mqtt.publish(alertTopic.c_str(), aout, an, true); // retain alert state
      Serial.println("Alert published:");
      serializeJsonPretty(ad, Serial);
      Serial.println();
    }
  } else {
    alertActive = false;
  }
}

static void setupSensors() {
  // PMS5003 on Serial2: RX=GPIO16 (from PMS TX), TX=GPIO17 (to PMS RX)
  Serial2.begin(9600, SERIAL_8N1, 16, 17);

  // I2C bus for SCD30, MAX30102, etc.
  Wire.begin();

  if (!scd30.begin()) {
    Serial.println("SCD30 not found. Check wiring.");
  } else {
    scd30.setMeasurementInterval(2); // seconds
  }

  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 not found. Check wiring.");
  } else {
    particleSensor.setup(); // default config
  }

#if USE_CCS811
  if (!ccs.begin()) {
    Serial.println("CCS811 not found.");
  } else {
    // Optional: set environmental data when SCD30 available
  }
#endif

  // #if USE_SSD1306
  // if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
  //   Serial.println("SSD1306 not found.");
  // } else {
  //   display.clearDisplay();
  //   display.setTextSize(1);
  //   display.setTextColor(WHITE);
  //   display.setCursor(0, 0);
  //   display.println("Air Monitor Ready");
  //   display.display();
  // }
  // #endif
}

void setup() {
  Serial.begin(115200);
  setupWifi();
  // NTP time for ISO timestamps
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  connectMqtt();
  setupSensors();
  lastTelemetry = millis();
  lastSensorRead = millis();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) setupWifi();
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();

  unsigned long now = millis();
  if (now - lastSensorRead >= SENSOR_READ_INTERVAL_MS) {
    lastSensorRead = now;
    readPMS();
    readSCD30();
    readMAX30102();
#if USE_CCS811
    readCCS811();
#endif
  }

  if (now - lastTelemetry >= TELEMETRY_INTERVAL_MS) {
    lastTelemetry = now;
    publishTelemetry();
  }
}


