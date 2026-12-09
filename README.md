# SEVC 2027 — Vehicle Telemetry & Control Firmware

Embedded firmware repository for the **Solar Electric Vehicle Championship (SEVC) 2027**, taking place in Chennai in late February 2027. This repository houses the multi-node software responsible for data acquisition, real-time driver dashboard, local data logging, and long-range wireless telemetry for the race strategy team.

---

## System Architecture

The vehicle's telemetry and control architecture is distributed across three microcontroller nodes communicating over a **3-node CAN/FDCAN bus** and dedicated **UART** links:

```text
[Motor Controller] ──┐
                     ├──( 3-Node CAN Bus )──► [STM32H750B-DK] ──( UART / Raw Hex )──► [ESP32-S3] ──► [LoRa] ──► Strategy Team
[BMS] ──► [STM32G491RET6] ┘                        │                                      ▲
               │                                   ▼                                      │
         [microSD Card]                    [TouchGFX Display]                        [IMU Sensor]
```

---

## Hardware Nodes & Responsibilities

### 1. STM32H750B-DK (`STM32H750XBH6`) — Central Bus Hub & Driver Dashboard

* **3-Node CAN Bus Aggregator:** Acts as the central receiver on the main vehicle CAN bus, collecting real-time powertrain telemetry from both the motor controller and the STM32G4 node.
* **Driver Dashboard (TouchGFX):** Renders the onboard driver interface using **TouchGFX**, displaying live speed/RPM, battery state of charge (SoC), pack voltage/current, motor temperature, and critical system warnings.
* **Telemetry Bridge (UART):** Packs and transmits consolidated vehicle telemetry frames in raw hexadecimal format to the ESP32-S3 over UART.

### 2. STM32G491RET6 — BMS Gateway & Local Data Logger

* **BMS Communication Gateway:** Interfaces directly with the Battery Management System (BMS), parsing battery telemetry (pack voltage, current, cell temperatures, SoC, and fault flags) and bridging it onto the main 3-node CAN bus for the STM32H7.
* **High-Capacity Local Storage:** Logs high-frequency powertrain and battery telemetry to an onboard **microSD card** for post-run diagnostics, endurance verification, and backup data recovery.

### 3. ESP32-S3 — Wireless Telemetry & Inertial Sensing Node

* **UART Telemetry Receiver:** Receives and parses raw hexadecimal telemetry packets streamed from the STM32H7.
* **Onboard Peripherals:**
  * **LoRa Transceiver:** Relays live vehicle telemetry over long-range RF to the pit/strategy ground station, enabling real-time energy management and race pacing decisions.
  * **IMU Sensor:** Measures multi-axis acceleration and vehicle orientation to track cornering loads, braking forces, and road inclination.

---

## Communication Interfaces

| Link | Protocol | Payload Format | Role |
| :--- | :--- | :--- | :--- |
| **Motor Controller ↔ H7 ↔ G4** | CAN / FDCAN | Standard / Extended CAN Frames | 3-node powertrain and battery telemetry bus |
| **BMS ↔ G4** | UART / CAN | BMS-specific frames | Battery pack health, voltage, current, and thermal telemetry |
| **H7 → ESP32-S3** | UART | Raw Hexadecimal Packets | Consolidated telemetry stream forwarded to wireless node |
| **ESP32-S3 → Pit Station** | LoRa (RF) | Binary / Hex Telemetry Frames | Real-time wireless downlink to the strategy team |
