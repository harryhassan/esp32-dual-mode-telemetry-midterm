# ESP32 Dual-Mode Sensor Telemetry & Actuation Controller

Mid-term IoT systems engineering project on the **ESP32** built with **PlatformIO** and simulated in **Wokwi**.

> **Branch Overview:**
> - `main` — **Task 3: Dual-Mode Controller & Cloud/Serial Telemetry**
> - [`variant/mid-task-1`](../../tree/variant/mid-task-1) — **Task 1: Environmental & Thermal PWM Mode**
> - [`variant/mid-task-2`](../../tree/variant/mid-task-2) — **Task 2: Proximity & Ultrasonic Actuation Mode**

---

## Problem Statement
Design and implement an ESP32 **Dual-Mode Sensor Telemetry & Actuation Controller** that switches between:
- **Mode 1 (Environmental & Thermal):** Measures temperature and humidity via `DHT22` (`GPIO 4`), illuminates a Green indicator LED (`GPIO 18`), and drives an analog cooling actuator via LEDC PWM (`GPIO 2`) scaled to temperature.
- **Mode 2 (Proximity & Distance):** Measures spatial distance via `HC-SR04` and triggers proximity visual/audio alerts.

---

## Simulation Screenshots
![Midterm Circuit](docs/images/midterm-circuit.png)
![Mode 1](docs/images/midterm-mode1.png)
![Mode 2](docs/images/midterm-mode2.png)

---

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)
