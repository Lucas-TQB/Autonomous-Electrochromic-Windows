# ESP32 Smart Electrochromic Window Controller

An embedded IoT control system powered by an **ESP32-WROOM-32D** designed to manage electrochromic window glass tinting, power switching, and status telemetry. The device runs an onboard asynchronous web server and OTA updates, providing real-time system feedback, manual overrides, automatic seasonal threshold adjustment, and network time synchronization.

---

## Key Features

- **Web Control Interface:** Integrated HTTP web server serving live system status, manual MOSFET actuation controls, and operational mode toggles.
- **Automated Seasonal Mode:** Autonomous switching based on dynamic photo-voltage feedback and seasonal thresholds (summer vs. winter limits).
- **Time Synchronization:** Timekeeping via NTP (`pool.ntp.org`) with automatic local time updates.
- **Hardware Telemetry:** Real-time ADC monitoring for circuit voltage and status display.
- **Custom Hardware PCB:** EAGLE schematics and 2-layer PCB layout tailored for ESP32 and high-voltage/power MOSFET drivers.

---

## Hardware Overview and Schematics 

### PCB Layout
![PCB Layout](Documents/Electrochromic_Windows_PCB.png)

### Circuit Schematic
![Circuit Schematic](Documents/Electrochromic_Windows_Schematic.png)

- **Microcontroller:** ESP32-WROOM-32D module
- **Drivers:** Supertex HT0440LG-G High-Voltage Isolated MOSFET Driver, NXP BUK7Y6R0-60E N-channel MOSFETs
- **Power & Regulation:** Recom R-78B2.5-2.0 switching regulator & SBR8U60P5 Schottky diodes
- **Sensing:** Voltage divider circuit on analog pins (GPIO 35) and LMT88 (LMT88DCKR) temperature sensor module

---

## Repository Structure

```text
smart-electrochromic-windows/
├── firmware/         # ESP32 C++/Arduino code
├── hardware/         # EAGLE schematic (.sch) & PCB layout (.brd) files
└── docs/             # Technical datasheets and mechanical dimensions
```

---

## Firmware Setup

1. Open the project in **PlatformIO** or the **Arduino IDE**.
2. Install the required libraries:
   - `WiFi.h`
   - `WebServer.h`
3. Configure your WiFi credentials in `firmware/src/main.cpp`:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
4. Compile and upload to the ESP32 module at `115200` baud.

---
