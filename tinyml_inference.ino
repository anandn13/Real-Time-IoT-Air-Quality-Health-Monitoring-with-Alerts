// TinyML inference sketch for ESP32 using TensorFlow Lite Micro
// Expects a model_data.h produced by: xxd -i air_model.tflite > model_data.h

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include <TensorFlowLite.h>
#include "tensorflow/lite/micro/kernels/micro_ops.h"
#include "tensorflow/lite/micro/micro_error_reporter.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "tensorflow/lite/version.h"

#include "model_data.h"

static const char* WIFI_SSID = "YOUR_SSID";
static const char* WIFI_PASS = "YOUR_PASS";
static const char* MQTT_BROKER = "192.168.1.100";
static const uint16_t MQTT_PORT = 1883;
static const char* DEVICE_ID = "esp32-001";

static const float THRESHOLD = 0.5f; // score >= threshold => unsafe

WiFiClient wifiClient2;
PubSubClient mqtt2(wifiClient2);

// TFLite Micro globals
static tflite::MicroErrorReporter tflErrorReporter;
static const tflite::Model* model = nullptr;
static tflite::MicroInterpreter* interpreter = nullptr;

static const int kTensorArenaSize = 12 * 1024;
static uint8_t tensor_arena[kTensorArenaSize];

static void setupWiFi2() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 60) { delay(250); tries++; }
}

static void connectMqtt2() {
  mqtt2.setServer(MQTT_BROKER, MQTT_PORT);
  while (!mqtt2.connected()) {
    if (!mqtt2.connect(DEVICE_ID)) { delay(1000); }
  }
}

static void setupTFLite() {
  model = tflite::GetModel(air_model_tflite);
  if (model->version() != TFLITE_SCHEMA_VERSION) {
    return;
  }
  static tflite::MicroOpResolver<6> resolver;
  resolver.AddBuiltin(tflite::BuiltinOperator_FULLY_CONNECTED, tflite::ops::micro::Register_FULLY_CONNECTED());
  resolver.AddBuiltin(tflite::BuiltinOperator_LOGISTIC, tflite::ops::micro::Register_LOGISTIC());
  resolver.AddBuiltin(tflite::BuiltinOperator_SOFTMAX, tflite::ops::micro::Register_SOFTMAX());
  resolver.AddBuiltin(tflite::BuiltinOperator_RESHAPE, tflite::ops::micro::Register_RESHAPE());
  resolver.AddBuiltin(tflite::BuiltinOperator_ADD, tflite::ops::micro::Register_ADD());
  resolver.AddBuiltin(tflite::BuiltinOperator_MUL, tflite::ops::micro::Register_MUL());

  static tflite::MicroInterpreter static_interpreter(
    model, resolver, tensor_arena, kTensorArenaSize, &tflErrorReporter);
  interpreter = &static_interpreter;
  interpreter->AllocateTensors();
}

static float run_inference(float features[6]) {
  TfLiteTensor* input = interpreter->input(0);
  for (int i = 0; i < 6; i++) input->data.f[i] = features[i];
  if (interpreter->Invoke() != kTfLiteOk) return -1.0f;
  TfLiteTensor* output = interpreter->output(0);
  return output->data.f[0];
}

static void publishAlert2(float score, float pm25, float co2) {
  StaticJsonDocument<256> ad;
  ad["device_id"] = DEVICE_ID;
  ad["alert_type"] = "ml_air_unsafe";
  ad["score"] = score;
  JsonObject s = ad.createNestedObject("sensors");
  s["pm2_5"] = pm25;
  s["co2"] = co2;
  char out[256];
  size_t n = serializeJson(ad, out);
  String topic = String("devices/") + DEVICE_ID + "/alerts";
  mqtt2.publish(topic.c_str(), out, n, true);
}

void setup() {
  Serial.begin(115200);
  setupWiFi2();
  connectMqtt2();
  setupTFLite();
}

static unsigned long lastRun = 0;
static const unsigned long RUN_INTERVAL = 2000;

void loop() {
  if (!mqtt2.connected()) connectMqtt2();
  mqtt2.loop();

  unsigned long now = millis();
  if (now - lastRun >= RUN_INTERVAL) {
    lastRun = now;
    // TODO: replace with actual sensor reads
    float pm2_5 = 10.0f;
    float pm10  = 12.0f;
    float co2   = 420.0f;
    float tvoc  = 30.0f;
    float temp  = 25.0f;
    float hum   = 45.0f;

    float features[6] = { pm2_5, pm10, co2, tvoc, temp, hum };
    float score = run_inference(features);
    Serial.printf("ML score: %.3f\n", score);
    if (score >= THRESHOLD) publishAlert2(score, pm2_5, co2);
  }
}


