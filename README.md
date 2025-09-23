# 🌍 Real-Time IoT Air Quality & Health Monitoring with Alerts 🚨

[![License](https://img.shields.io/github/license/anandn13/Real-Time-IoT-Air-Quality-Health-Monitoring-with-Alerts)](LICENSE)
[![Made with ESP32](https://img.shields.io/badge/ESP32-Enabled-blue)](https://www.espressif.com/en/products/socs/esp32)
[![MQTT](https://img.shields.io/badge/MQTT-Enabled-green)](https://mqtt.org/)
[![Node-RED](https://img.shields.io/badge/Node--RED-Dashboard-red)](https://nodered.org/)

---

## 📝 Project Overview

**Real-Time IoT Air Quality & Health Monitor** is an ESP32-based hardware and software solution designed to continuously measure critical air quality parameters (PM2.5, CO₂, VOC, temperature, humidity) and vital health signs (heart rate, SpO₂). The system runs on-device anomaly detection/TinyML models, streams telemetry to the cloud via MQTT, displays data on a Node-RED dashboard, and delivers instant (<1s) alerts to a mobile Android application.

---

## 🚀 Features

- **Multi-Sensor Support**: PM2.5, CO₂, VOC, Temperature 🌡️, Humidity 💧, Heart Rate ❤️, SpO₂
- **Local Anomaly Detection**: TinyML models for smart events and abnormal readings 🤖
- **MQTT Streaming**: Real-time data push to cloud or local broker 📡
- **Dashboard Integration**: Node-RED dashboard for visualization 📊
- **Mobile Alerts**: Push notifications to Android app within 1 second 📱
- **Modular Codebase**: C++ (firmware), Java (Android), Python (Node-RED & backend scripts)
- **Open Source & Customizable**

---

## 🏗️ System Architecture

```mermaid
graph TD;
    ESP32-->|Sensor Data|Sensors
    ESP32-->|MQTT|Broker
    Broker-->|Node-RED Dashboard|NodeRED
    Broker-->|Android App|MobileApp
    ESP32-->|Local ML Detection|TinyML
```

### **Hardware Components**

- ESP32 Dev Board
- PMS5003 (PM2.5 Sensor)
- SCD30 (CO₂ + Humidity + Temperature)
- MQ-135 (VOC Sensor)
- MAX30102 (Heart Rate & SpO₂)
- OLED Display (Optional)
- WiFi/Bluetooth Module

### **Software Stack**

- **Firmware**: C++ (Arduino/ESP-IDF)
- **Mobile App**: Java (Android Studio)
- **Backend**: Python (MQTT Broker, Node-RED flows, ML scripts)
- **Dashboard**: Node-RED

---

## 🛠️ Setup & Installation

### 1. **Hardware Assembly**

- Connect all sensors to ESP32 (follow pinout in `/docs/hardware_schematic.pdf`)
- Power up the ESP32 and ensure WiFi connectivity

### 2. **Firmware Flashing**

- Clone this repo:  
  ```bash
  git clone https://github.com/anandn13/Real-Time-IoT-Air-Quality-Health-Monitoring-with-Alerts.git
  cd Real-Time-IoT-Air-Quality-Health-Monitoring-with-Alerts/firmware
  ```
- Edit `config.h` (WiFi, MQTT broker settings)
- Flash using Arduino IDE or ESP-IDF:
  ```bash
  idf.py build
  idf.py -p <PORT> flash
  ```

### 3. **Node-RED Dashboard**

- Install Node-RED: `npm install -g node-red`
- Import flows from `/node-red/flows.json`
- Start Node-RED: `node-red`
- Access dashboard at `http://localhost:1880/ui`

### 4. **MQTT Broker Setup**

- Use Mosquitto or EMQX:
  ```bash
  sudo apt-get install mosquitto
  mosquitto
  ```
- Set broker details in firmware and Node-RED

### 5. **Android App**

- Open `/android` in Android Studio
- Configure MQTT broker IP in `AppConfig.java`
- Build & run on your device/emulator

---

## 🧠 TinyML & Anomaly Detection

- The ESP32 runs lightweight ML models for local anomaly detection.
- Models are trained using data in `/ml/training_data/`
- Use Edge Impulse or TensorFlow Lite Micro for retraining.
- Deploy model by replacing `/firmware/include/model.h` and reflashing.

---

## 📡 Data Flow

1. Sensors → ESP32 → TinyML Detection
2. ESP32 → MQTT Publish (`/iot/aqhealth`)
3. MQTT Broker → Node-RED Dashboard + Mobile App
4. Alerts triggered for anomalies, sent instantly to mobile

---

## 📱 Mobile Alerts

- Android app receives push notifications using MQTT subscriptions.
- Alerts for abnormal vitals, hazardous air readings.
- See `/android` for source and setup.

---

## 📊 Node-RED Dashboard

- Real-time graphs for all sensor data
- Historical data storage optional
- Customizable UI (`/node-red/flows.json`)

---

## 🛡️ Security

- MQTT supports SSL/TLS (see `/docs/mqtt_ssl_example.md`)
- Device authentication via tokens (see `/firmware/include/auth.h`)
- Optional user login for dashboard/app

---

## 📁 Repo Structure

```
Real-Time-IoT-Air-Quality-Health-Monitoring-with-Alerts/
├── firmware/          # ESP32 C++ source code
├── android/           # Java Android app
├── node-red/          # Node-RED flows
├── ml/                # ML models & training data
├── docs/              # Schematics, setup guides
├── scripts/           # Python helpers
└── README.md
```

---

## 🧑‍💻 Contributing

- Fork the repo and submit pull requests!
- Check `CONTRIBUTING.md` for guidelines
- Open issues for bugs, features, or help

---

## 🗣️ Contact & Support

- **Author**: T Anandha Bagavathi 
- **Email**: anandhabagavathileos@gmail.com  
- **GitHub**: [@anandn13](https://github.com/anandn13)

---

## 🎉 Acknowledgements

- ESP32 Community
- Node-RED
- MQTT.org
- Open Source ML (Edge Impulse, TFLite Micro)
- Sensor vendors

---

## 📄 License

This project is [MIT Licensed](LICENSE).

---

> **Made with ❤️ for clean air & health, powered by IoT and AI!**
