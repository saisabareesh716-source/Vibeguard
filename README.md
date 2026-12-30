# VibeGuard: Automated Motor Failover System

**Real-Time Mechanical Disturbance Sensing and Standby Motor Switching Using ESP32 and MPU6050**

Developed by **Team Jarvis** — KPR Institute of Engineering and Technology (KPRIET), Arasur, Coimbatore (Fusion Hackathon 2026).

---

## Overview

Industrial motors frequently fail due to abnormal mechanical vibrations without prior warning, leading to unexpected downtime. **VibeGuard** continuously monitors a primary motor (**Motor 1**) using an **MPU6050 accelerometer** mounted at a 4–5 cm mechanical offset. When vibration crosses the safety threshold across two consecutive readings, the **ESP32** isolates Motor 1, engages the standby **Motor 2** via a 2-channel relay, and triggers visual/audio alerts through an OLED display, red LED, and active buzzer.

## Key Features

- **21 Hz Hardware Low-Pass Filter:** Configured via MPU6050 register `0x1A -> 0x04` to suppress steady motor buzz and high-frequency noise.
- **Manhattan Deviation Formula:** Computes real-time acceleration deviation against the calibrated stationary baseline:
  $$\Delta A = \vert{}A_x - A_{x0}\vert{} + \vert{}A_y - A_{y0}\vert{} + \vert{}A_z - A_{z0}\vert{} \ge 0.58\text{ g}$$
- **2-Hit Confirmation Logic:** Requires `REQUIRED_HITS = 2` consecutive threshold crossings to prevent false trips from single taps or bumps.
- **Latched Failover & Manual Reset:** Keeps backup **Motor 2** running until the operator presses the ESP32 `EN` button to recalibrate and restore Motor 1.
- **Local Status & Alerts:** 0.96" SSD1306 I2C OLED display, green/red indicator LEDs, and an active buzzer with a mute rocker switch.
- **Offline Operation:** Runs completely locally with no internet dependency.

## Hardware Components

- ESP32 DevKit V1
- MPU6050 3-Axis Accelerometer/Gyroscope (I2C: `0x68`)
- 0.96" SSD1306 I2C OLED Display (I2C: `0x3C`)
- 2-Channel 5V Relay Module
- 2× DC Motors (Primary Motor 1 & Backup Motor 2)
- Active Buzzer & Rocker Switches (Main Power / Buzzer Mute)
- Green & Red LEDs (with 220–330Ω resistors)
- Breadboard, Jumper Wires, and Custom Enclosure (25 × 18 × 6.5 cm)

## Pin Mapping (ESP32 DevKit V1)

| Component | Module Pin | ESP32 Pin / Rail |
| :--- | :--- | :--- |
| **MPU6050 Accelerometer** | `VCC` / `GND` / `SDA` / `SCL` | `3.3V` / `GND` / `D21` / `D22` |
| **0.96" SSD1306 OLED** | `VCC` / `GND` / `SDA` / `SCL` | `3.3V` / `GND` / `D21` / `D22` |
| **2-Channel Relay (Control)** | `VCC` / `GND` / `IN1` / `IN2` | `5V (VIN)` / `GND` / `D26` / `D27` |
| **Active Buzzer (with switch)** | `+` / `-` | `D25` (via switch) / `GND` |
| **Green LED (Normal)** | Anode / Cathode | `D32` / `GND` |
| **Red LED (Fault)** | Anode / Cathode | `D33` / `GND` |

> **Note:** On the relay output side, connect your external motor power supply `+` to both `COM` terminals, `NO` terminals to Motor 1 `+` and Motor 2 `+`, and both motor `-` terminals to common ground.

## Repository Structure

```text
VibeGuard/
├── main.c                 # Entry point & initialization
├── vibeguard.h            # Shared macros, pin definitions & structs
├── config.c               # Threshold & baseline config loader/saver
├── sensor.c               # Manhattan deviation & baseline calibration
├── failover.c             # 2-hit confirmation & latched failover logic
├── relay.c                # Motor relay, LED & buzzer status control
├── search.c               # Log viewer & event keyword search
├── utility.c              # Timestamps & console helpers
├── gui.c                  # Interactive console dashboard
├── VibeGuard.dev          # Dev-C++ project file
├── VibeGuard.layout       # Dev-C++ layout file
├── Makefile.win           # MinGW / Dev-C++ build Makefile
├── config.txt             # Default parameters (threshold, baseline)
├── sensor_logs.txt        # Recorded vibration logs
├── failover_events.txt    # Failover & reset event history
├── FLOWCHART_STEPS.txt    # System logic flowchart steps
├── GUI_SETUP_README.txt   # Dashboard setup instructions
├── TESTING_GUIDE.txt      # Functional test cases
├── TEAM_MODULE_GUIDE.txt  # Module allocation
└── README.md              # Project documentation
