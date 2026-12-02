<div align="center">

# ManuGrip

**An ESP8266-based pressure-monitoring prototype for handling fragile artefacts and materials.**

![Arduino](https://img.shields.io/badge/Arduino-00979D?logo=arduino&logoColor=white)
![ESP8266](https://img.shields.io/badge/ESP8266-IoT-orange)
![C++](https://img.shields.io/badge/C%2B%2B-F34B7D?logo=cplusplus&logoColor=white)

[Hardware](#hardware) · [Firmware setup](#firmware-setup) · [Calibration](#calibration-and-safety)

</div>

## Overview

ManuGrip is an embedded pressure-monitoring prototype intended for environments where the amount of force applied while handling delicate objects matters — for example, manuscripts, archival material, or fragile exhibition artefacts.

A force-sensitive resistor (FSR) provides an analogue reading to an ESP8266/NodeMCU. The firmware converts the raw reading using a configurable calibration function, serves a small web interface over the local network, and uses LEDs to indicate the recording/pressure state.

## Features

- Live pressure reading from an FSR sensor.
- Configurable calibration offset and scale factor in firmware.
- Local Wi-Fi web server hosted by the ESP8266.
- mDNS access using `http://manugrip.local` where supported by the local network.
- User/administrator interface pages stored in LittleFS.
- Recording state and session-reading endpoints.
- LED indicators for operating and pressure states.

## Hardware

The supplied sketch targets an **ESP8266 / NodeMCU** board, not an ESP32.

| Component | Connection in supplied sketch |
|---|---|
| Force-sensitive resistor | `A0` |
| Green LED | `D1` |
| Yellow LED | `D2` |
| Red LED | `D0` |
| Wi-Fi | ESP8266 onboard radio |

Use an appropriate resistor/voltage divider for the FSR circuit and confirm that the analogue input voltage is within the limits of your exact ESP8266 board. Do not connect an unknown sensor circuit directly without checking the board's electrical specifications.

## Technology

- Arduino C++
- ESP8266 Wi-Fi and web-server libraries
- LittleFS for the embedded HTML interface
- ESP8266 mDNS
- ArduinoJson
- HTML, CSS, and JavaScript for the device-hosted pages

## Repository structure

```text
manugrip/
├── MANUGRIP.ino
├── data/                       # LittleFS web assets uploaded to the board
│   ├── choose.html
│   ├── alogin.html
│   ├── ulogin.html
│   ├── urecord.html
│   └── readings.html
├── docs/
│   ├── wiring.md
│   ├── calibration.md
│   └── screenshots/
├── README.md
└── .gitignore
```

Keep the `data/` directory as the LittleFS filesystem source. Do not copy a large collection of unrelated bundled Arduino libraries into the repository; document and install only the dependencies actually used, after checking their licences.

## Firmware setup

### Prerequisites

- Arduino IDE.
- ESP8266 board support package installed through Boards Manager.
- A compatible ESP8266/NodeMCU development board.
- FSR sensor, LEDs, resistors, breadboard, and wiring.
- ArduinoJson library installed through Library Manager.
- LittleFS upload support for the selected ESP8266 board/core version.

### 1. Clone the repository

```bash
git clone https://github.com/vijayadi090405/manugrip.git
cd manugrip
```

### 2. Configure Wi-Fi credentials safely

Before compiling, replace the hardcoded credentials in the original sketch. The public version should read credentials from a local ignored header (for example, `secrets.h`) or use a Wi-Fi provisioning flow. Commit only a `secrets.example.h` containing placeholder values, never your real SSID/password.

### 3. Configure the board

1. Open `MANUGRIP.ino` in Arduino IDE.
2. Select the correct ESP8266 board and serial port.
3. Install the required libraries.
4. Confirm the LittleFS data-upload tool matches the installed ESP8266 core version.
5. Upload the contents of `data/` to the board's LittleFS filesystem.
6. Upload the firmware sketch.

### 4. Connect and open the interface

1. Power the board and open the Serial Monitor at `9600` baud.
2. Wait for the device to connect to the configured Wi-Fi network.
3. Note the local IP address printed in the Serial Monitor.
4. Open `http://manugrip.local` if mDNS is supported, or use the printed IP address.

The device and the browser must be on a network that allows local device communication.

## Calibration and safety

The supplied sketch uses a simple linear conversion with an offset and scale factor. These values are prototype calibration constants, not a traceable force measurement. Calibrate against known reference loads and the exact sensor/mechanical arrangement before interpreting the readings. Document units, calibration range, repeatability, drift, and sensor limitations.

The current firmware toggles the red LED when the calculated reading exceeds its configured threshold. It should not be used as a certified safety instrument or as the sole protection for valuable artefacts. Add a hardware fail-safe and test alarm behaviour before any real conservation use.

## Device API

The supplied firmware exposes local routes including:

- `GET /pressure` — returns the current pressure reading while recording is active.
- `GET /getSessions` — returns the in-memory session data.
- `POST /saveSession` — appends a session payload.

Session storage in the supplied sketch is held in runtime memory; do not assume it survives power loss unless persistent storage is implemented and tested.

## Demo

- **Hardware walkthrough:** `<!-- Add video URL -->`
- **Screenshots:** `docs/screenshots/`
- **Wiring diagram:** `docs/wiring.md`

## Limitations

- This is a prototype and the pressure conversion requires calibration.
- The supplied firmware uses a local-network web server and is not a cloud-hosted application.
- Wi-Fi credentials must be moved out of source code before public release.
- Network security, authentication, persistent storage, and robust sensor fault detection should be improved before deployment.
