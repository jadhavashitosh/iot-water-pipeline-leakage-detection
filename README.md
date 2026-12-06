# iot-water-pipeline-leakage-detection
Real-time water pipeline leakage detection using ESP32, LoRa communication, flow sensors and pressure monitoring.

# Real-Time Water Pipeline Leakage Detection Using IoT

**An IoT-based multi-node water pipeline monitoring system for detecting potential water leakage using flow sensors, pressure sensors, ESP32 and LoRa wireless communication.**

## 📌 Project Overview

Water leakage in distribution pipelines leads to significant water wastage and resource loss. This project proposes a real-time water pipeline leakage detection system using IoT technology.

The system uses multiple ESP32-based monitoring nodes to measure water flow and pressure at different pipeline locations. Sensor data is transmitted wirelessly using LoRa communication (SX1278) to a central monitoring node, where variations in flow and pressure are analyzed to identify potential leakage conditions.

## 🎯 Objectives

- Monitor water flow at multiple pipeline locations.
- Measure pipeline pressure at different monitoring points.
- Detect abnormal flow and pressure variations.
- Establish wireless communication between monitoring nodes.
- Identify potential leakage conditions in real time.
- Minimize water wastage through early detection.

## ⚙️ Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 Development Board | 3 | Sensor monitoring and processing |
| YF-S201 Flow Sensor | 3 | Water flow measurement |
| BMP280 Sensor | 3 | Pressure measurement |
| LoRa RA-02 SX1278 (433 MHz) | 3 | Wireless communication |
| Solenoid Valve | As implemented | Water flow control |
| Li-ion Battery | As required | Power supply |
| Solar Panel | As required | Battery charging |

## 💻 Technologies Used

- Embedded C
- ESP32
- IoT
- LoRa Wireless Communication
- SX1278
- SPI Communication
- I2C Communication
- YF-S201 Water Flow Sensor
- BMP280 Sensor

## 🏗️ System Architecture

The project consists of three monitoring nodes and a central monitoring node.

```text
       WATER PIPELINE
              |
      +-------+-------+
      |               |
  Monitoring       Monitoring
    Node 1           Node 2
      |               |
  ESP32 +           ESP32 +
  Sensors           Sensors
      |               |
     LoRa            LoRa
      |               |
      +-------+-------+
              |
         Monitoring
           Node 3
              |
         ESP32 + Sensors
              |
             LoRa
              |
              v
      CENTRAL MONITORING
             NODE
              |
      Data Processing
              |
      Flow & Pressure
         Comparison
              |
       Leakage Detection
              |
       Solenoid Control
```

*The diagram represents the conceptual system architecture. Update it if your final node connections differ.*

## 🔄 Working Principle

1. Three ESP32-based monitoring nodes are installed at different pipeline locations.
2. YF-S201 sensors measure water flow at each monitoring point.
3. BMP280 sensors collect pressure readings.
4. Each ESP32 processes the sensor readings.
5. LoRa RA-02 modules transmit monitoring data wirelessly to the central node.
6. The central node compares flow and pressure variations between pipeline sections.
7. If abnormal variations cross the configured thresholds, the system identifies a potential leakage condition.

## 📊 Leakage Detection Parameters

| Parameter | Configured Threshold |
|---|---:|
| Flow Difference | 0.5 L/min |
| Pressure Difference | 10 kPa |

These are project configuration thresholds and should be calibrated and validated against actual pipeline operating conditions.

## ⭐ Key Features

- Multi-node pipeline monitoring.
- Real-time water flow monitoring.
- Pressure monitoring.
- Long-range wireless communication using LoRa.
- Flow and pressure-based leakage detection.
- ESP32-based distributed architecture.
- Battery and solar-powered operation.
- Potential integration with automated solenoid valve control.

## 📁 Repository Structure

```text
iot-water-pipeline-leakage-detection/
│
├── ESP32_Node_1/
│   └── node1.ino
│
├── ESP32_Node_2/
│   └── node2.ino
│
├── ESP32_Node_3/
│   └── node3.ino
│
├── Central_Node/
│   └── central_node.ino
│
├── Circuit_Diagrams/
│
├── Hardware_Images/
│
├── Documentation/
│
└── README.md
```

## 🚀 Applications

- Municipal water distribution systems.
- Industrial water pipelines.
- Agricultural irrigation systems.
- Smart water management.
- Residential water distribution networks.

## 🔮 Future Enhancements

- Web-based real-time monitoring dashboard.
- SMS or mobile notifications.
- Historical sensor data analysis.
- Improved leakage localization.
- Automated valve operation.
- Solar-powered energy optimization.

## 👨‍💻 Project Information

**Project Title:** Real-Time Water Pipeline Leakage Detection Using IoT

**Project Type:** BE Final Year Engineering Project

**Domain:** Embedded Systems and Internet of Things

**Author:** Ashutosh Rangnath Jadhav

## 📜 Note

This repository contains the source code, hardware details, circuit diagrams and project documentation. The implementation and documentation will be updated as the project evolves.
