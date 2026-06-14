# Advanced Embedded Systems Project: STM32 & ESP32 Integration

![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)
![STM32](https://img.shields.io/badge/MCU-STM32F4-blue)
![ESP32](https://img.shields.io/badge/SoC-ESP32S3-red)

A comprehensive engineering project demonstrating a complex embedded architecture utilizing an **STM32** microcontroller and an **ESP32** module. The system integrates multiple sensors, real-time control (stepper motors, displays), and an asynchronous web server for remote monitoring and telemetry.

---

## 📖 Features

- **Master-Slave Architecture**: The STM32 acts as the system master, processing sensor data and controlling peripherals. The ESP32 acts as a slave co-processor handling Wi-Fi communication and video streaming.
- **I2C Telemetry Synchronization**: Custom, robust I2C communication protocol between STM32 and ESP32.
- **Remote Monitoring**: Built-in Asynchronous Web Server on ESP32 exposing REST-like APIs and providing an interactive UI.
- **Hardware Integration**:
  - Precision motor control (L6470 Stepper Motor Driver)
  - IMU integration (IKS01A2 shield) for orientation tracking
  - Temperature sensing (DS18B20 and NTC Thermistors)
  - Camera module support for live streaming
- **Custom PCB Design**: Designed in KiCad. All hardware files are available in the `Hardware_PCB` directory.

## 🏗️ Repository Structure

The repository is modularly structured to keep hardware and firmware separated:

```text
.
├── ESP32_Firmware/     # PlatformIO project containing the ESP32 code (Web Server, Camera, I2C Slave)
├── STM32_Firmware/     # STM32CubeIDE project containing the bare-metal/HAL STM32 code
├── Hardware_PCB/       # KiCad project files, Schematics, and Gerber files for manufacturing
└── README.md           # Project documentation
```

## 🛠️ Tech Stack & Requirements

### STM32 Firmware
- **MCU**: STM32F401RE (Nucleo Board)
- **IDE**: STM32CubeIDE
- **Framework**: STM32 HAL Library
- **Key Modules**: DMA, I2C, SPI, ADC, Timers.

### ESP32 Firmware
- **SoC**: ESP32-S3
- **IDE**: VSCode + PlatformIO
- **Framework**: Arduino Core for ESP32
- **Key Modules**: ESPAsyncWebServer, Wire (I2C Slave), ESP32 Camera.

### PCB Hardware
- **Tool**: KiCad 7+
- **Design**: Two-layer board with motor driver, power management, and sensor breakouts.

## 🚀 Getting Started

### 1. Building the STM32 Firmware
1. Open STM32CubeIDE.
2. Select `File -> Import... -> General -> Existing Projects into Workspace`.
3. Choose the `STM32_Firmware/main_code` directory.
4. Build the project (`Project -> Build Project`) and flash it to the Nucleo board.

### 2. Building the ESP32 Firmware
1. Open VSCode with the PlatformIO extension installed.
2. Click `Open Project` and select the `ESP32_Firmware/main_esp` directory.
3. Connect the ESP32 via USB and click the **Upload** button in the PlatformIO toolbar.
4. Open the Serial Monitor at `115200` baud to view the AP startup sequence and IP address.

## 📡 Wi-Fi Configuration

By default, the ESP32 starts in Access Point (SoftAP) mode:
- **SSID**: `ESP32S3`
- **Password**: `12345678`

Connect your phone or laptop to this network and navigate to the IP address printed in the Serial Monitor (typically `192.168.4.1`) to access the web dashboard.

---
*Created as part of an Engineering Thesis (Praca Inżynierska).*
