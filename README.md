<div align="center">

# ✋ ManuGrip

**A wearable fingertip pressure monitor for handling fragile manuscripts and artefacts. It measures how hard you press in real time and alerts you when it's too much.**

![ESP8266](https://img.shields.io/badge/ESP8266-NodeMCU-E7352C?style=flat-square&logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-C%2B%2B-00979D?style=flat-square&logo=arduino&logoColor=white)
![LittleFS](https://img.shields.io/badge/LittleFS-web%20UI-555?style=flat-square)
![HTML](https://img.shields.io/badge/HTML%2FCSS%2FJS-device%20pages-E34F26?style=flat-square&logo=html5&logoColor=white)

[How it works](#%EF%B8%8F-how-it-works) · [Hardware](#-hardware) · [Setup](#-setup) · [API](#-device-api)

</div>

---

## 💡 The problem

Rare manuscripts, palm-leaf texts and museum artefacts can be damaged by **too much grip pressure**, and handlers can't feel the difference reliably. ManuGrip puts a force sensor on the handler's fingertip, streams readings to any phone or laptop on the same Wi-Fi, and lights a **red LED** as soon as pressure crosses a safe threshold.

## ✨ Features

- 📡 **Live readings**: the sensor is sampled and served to the browser in real time
- 🚨 **Over-pressure alert**: red LED when the reading goes above the threshold (default `5` units)
- 🟢🟡 **Status LEDs**: green = idle/logged in, yellow = recording
- 🌐 **Self-hosted web app**: the ESP8266 serves its own pages from LittleFS, so no cloud or app install is needed
- 🔗 **mDNS**: open `http://manugrip.local` instead of looking up an IP
- 👥 **Two roles**: an **employee** records handling sessions; an **authenticator** (supervisor) reviews everyone's readings
- 🎚️ **Tunable calibration**: offset and scale factor in firmware

## ⚙️ How it works

```mermaid
flowchart LR
    FSR[Force-sensitive<br/>resistor] -- analog A0 --> ESP[ESP8266<br/>NodeMCU]
    ESP --> LED[🟢 🟡 🔴 LEDs]
    ESP -- Wi-Fi · HTTP :80 --> B[Browser<br/>manugrip.local]
    B -- GET /pressure --> ESP
    B -- POST /saveSession --> ESP
```

**Reading → pressure:** `pressure = (raw − 30) × 0.015 + 0.3` (see `calibratePressure()` in the sketch)

## 🔌 Hardware

| Component | NodeMCU pin |
|---|---|
| Force-sensitive resistor (FSR) via voltage divider | `A0` |
| 🟢 Green LED (+ resistor) | `D1` |
| 🟡 Yellow LED (+ resistor) | `D2` |
| 🔴 Red LED (+ resistor) | `D0` |

You'll need an ESP8266 NodeMCU board, an FSR (e.g. FSR402), a 10 kΩ resistor for the divider, 3 LEDs with about 220 Ω resistors, a breadboard and jumper wires.

## 🚀 Setup

### 1. Install the tools (one time)

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. **File → Preferences → Additional Boards Manager URLs**, add:
   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
3. **Tools → Board → Boards Manager**, install **esp8266**.
4. **Sketch → Include Library → Manage Libraries**, install **ArduinoJson**.
5. Install the LittleFS uploader plugin:
   - **Arduino IDE 2.x:** [arduino-littlefs-upload](https://github.com/earlephilhower/arduino-littlefs-upload)
   - **Arduino IDE 1.8.x:** [arduino-esp8266littlefs-plugin](https://github.com/earlephilhower/arduino-esp8266littlefs-plugin)

### 2. Get the code and add your Wi-Fi

```bash
git clone https://github.com/vijayadi090405/manugrip.git
```

Rename the folder to `MANUGRIP` (Arduino requires the folder name to match the `.ino`). Open `MANUGRIP.ino` and edit **lines 12–13**:

```cpp
char ssid[] = "YourWiFiName";
char pass[] = "YourWiFiPassword";
```

> [!CAUTION]
> Don't commit your real Wi-Fi password.

### 3. Flash the board

1. **Tools → Board → NodeMCU 1.0 (ESP-12E Module)** and select the right COM port.
2. Upload the web pages: **Ctrl+Shift+P → "Upload LittleFS to Pico/ESP8266/ESP32"** (IDE 2.x) or **Tools → ESP8266 LittleFS Data Upload** (IDE 1.8). This flashes everything in `data/`.
3. Click **Upload** to flash the sketch.

### 4. Open the app

1. Open **Serial Monitor** at **9600 baud** and wait for the IP address.
2. On a phone or laptop on the **same Wi-Fi**, go to **http://manugrip.local** (or the printed IP).
3. Choose **Employee** to record or **Authenticator** to review readings.

## 🛰️ Device API

| Method | Route | Description |
|---|---|---|
| `GET` | `/pressure` | Current reading `{"pressure": 1.23}` (only while recording) |
| `GET` | `/getSessions` | All saved sessions (JSON array) |
| `POST` | `/saveSession` | Append a session (JSON body) |
| `GET` | `/`, `/alogin.html`, `/ulogin.html`, `/urecord.html`, `/readings.html` | Web pages |

## 📁 Project structure

```text
manugrip/
├── MANUGRIP.ino          # firmware: Wi-Fi, web server, sensor, LEDs
├── data/                 # web UI flashed to LittleFS
│   ├── choose.html       # role selection
│   ├── ulogin.html       # employee login
│   ├── urecord.html      # live recording view
│   ├── alogin.html       # authenticator login
│   └── readings.html     # session review
└── docs/
    └── Software-Requirements-Specification.pdf
```

## ⚠️ Prototype limitations

- Readings are in **uncalibrated units**. Calibrate against known weights before relying on them.
- Sessions live in RAM and are **lost on power-off**.
- The authenticator login is a client-side demo check (change it in `data/alogin.html`), not real security.
- This is a handling aid, not a certified safety device.

## 🗺️ Roadmap

- [ ] Save sessions to LittleFS so they survive reboots
- [ ] Gram/Newton calibration using reference weights
- [ ] Buzzer/vibration feedback and battery power (as specified in the SRS)
- [ ] Server-side authentication
