## 🌐 Tactical IoT & Sensing Monorepo

All-in-one repository for field-ready communication and sensing systems:

- 🔗 Mesh networking over ESP-NOW (`mesh-comm/`)
- 🛰️ Anti-drone defense simulation UI (`Anti-Drone Defense Simulation/`)
- 🌱 Real-time air quality & vitals monitor on ESP32 (`firmware/`, `flows/`, `android/`, `src/tinyml/`)

Built for resilience, low-latency alerts, and easy dashboards. MIT licensed.

---

## ✨ Highlights

- **Resilient Mesh**: Peer-to-peer ESP32 messaging without Wi‑Fi or Internet
- **Rapid Alerts**: <1s notifications via MQTT + Android sample
- **Dashboards**: Streamlit and Node‑RED for visualization and logs
- **Edge ML (optional)**: TinyML inference on ESP32 (TFLite Micro)

---

## 📦 Repository Map

```
firmware/esp32/           # IoT air quality & vitals ESP32 sketch
src/tinyml/               # TinyML inference example (TFLite Micro)
flows/                    # Node-RED dashboards (alerts & telemetry)
mesh-comm/                # ESP-NOW mesh network + Streamlit tools
Anti-Drone Defense Simulation/ # Software-only CV simulation (Streamlit)
android/                  # Minimal MQTT alert sample app
ml/                       # Training scripts for TinyML
MOSQUITTO.md              # Broker setup and commands
platformio.ini            # PlatformIO config for ESP32
LICENSE                   # MIT license
```

---

## 🚀 Quickstart

### 1) ESP32 Air Quality & Vitals
- Firmware: `firmware/esp32/main.ino` (PlatformIO/Arduino IDE)
- Configure Wi‑Fi/MQTT and sensor toggles at the top of the sketch
- Dashboards: import `flows/*.json` into Node‑RED
- Android sample under `android/` for alerts

Key sensors: PMS5003 (PM), SCD30 or MH‑Z19B (CO₂), CCS811 (TVOC), MAX30102 (HR/SpO₂)

### 2) Mesh Communication (ESP‑NOW)
- Firmware: `mesh-comm/firmware/mesh_node/mesh_node.ino`
- Tools: Streamlit dashboard `mesh-comm/dashboard/app.py`, CSV logger `logger.py`

### 3) Anti‑Drone Simulation (software‑only)
- App entry: `Anti-Drone Defense Simulation/app/main.py` (Streamlit)
- Install from that folder’s `requirements.txt`

---

## 🧰 Development

### Prerequisites
- Python 3.9+
- ESP32 toolchain (Arduino IDE or PlatformIO)
- Node‑RED (for dashboards, optional)

### Setup
```bash
# Mesh tools
cd mesh-comm && pip install -r requirements.txt

# Anti-drone simulation
cd "Anti-Drone Defense Simulation" && pip install -r requirements.txt
```

### Run
```bash
# Mesh dashboard
streamlit run mesh-comm/dashboard/app.py

# Anti-drone simulation UI
cd "Anti-Drone Defense Simulation/app" && streamlit run main.py
```

---

## 🔒 Security & Safety
- Mesh PSK XOR obfuscation is for demo; upgrade to AES for production
- Anti‑drone project is a simulation for educational use only
- See `SECURITY.md` for vulnerability disclosure process

---

## 🧭 Component READMEs
- Mesh: `mesh-comm/README.md`
- Anti‑drone: `Anti-Drone Defense Simulation/README.md`
- ESP32 firmware and TinyML: see files in `firmware/` and `src/tinyml/`

---

## 🤝 Contributing
We welcome issues and PRs! Please read `CONTRIBUTING.md` and follow the `CODE_OF_CONDUCT.md`.

---

## 📄 License
MIT — see `LICENSE`.

---

## 📣 Contact
- Name: YOUR NAME HERE
- Email: your.email@example.com
- GitHub: https://github.com/your-username
- LinkedIn: https://www.linkedin.com/in/your-handle

Open an issue for bugs and feature requests. For security matters, follow `SECURITY.md`.
