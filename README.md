# AI-Based Automatic Fan Control

An AI-powered smart room monitoring system that uses real-time person detection to automatically control a virtual fan through MQTT communication.

## Project Overview

The AI-Based Automatic Fan Control system detects human presence using the YOLOv8 object detection model. When a person is detected, the system sends an MQTT command to switch the fan ON. When the room remains empty for three seconds, it sends another command to switch the fan OFF.

The project integrates computer vision, artificial intelligence, IoT communication, and an ESP32-based simulation.

**Project Category:** IoT Integration  
**Technology:** AI + IoT  
**Hardware Environment:** Software-simulated ESP32 and fan

## Objectives

- Detect human presence using YOLOv8.
- Process live camera frames using OpenCV.
- Automate fan ON/OFF decisions based on person detection.
- Establish MQTT communication using HiveMQ.
- Control a simulated ESP32 through MQTT messages.
- Display real-time detection and fan status.

## System Architecture

```text
        Camera Input
             |
             v
      OpenCV Frame Capture
             |
             v
       YOLOv8 Detection
             |
             v
      Python Control Logic
             |
       Person Detected?
          /       \
        YES        NO
         |          |
         v          v
      FAN ON    Wait 3 Seconds
         |          |
         |       FAN OFF
         |          |
         +-----+----+
               |
               v
         MQTT Publisher
               |
               v
          HiveMQ Broker
               |
               v
       Simulated ESP32
               |
               v
         Virtual Fan
```

## Technologies Used

| Technology | Purpose |
|---|---|
| Python | Main application and control logic |
| YOLOv8 | Person detection |
| OpenCV | Camera frame processing |
| Google Colab | Development and execution environment |
| Paho MQTT | MQTT communication |
| HiveMQ | MQTT broker |
| ESP32 | Simulated IoT controller |
| Wokwi | ESP32 simulation |
| HTML/CSS | Monitoring dashboard |

## Working Principle

### 1. Camera Capture

The camera captures frames continuously. OpenCV processes the frames and passes them to the YOLOv8 model.

### 2. Person Detection

YOLOv8 identifies objects in each frame. The system checks for the `person` class (class ID 0).

The configured detection confidence threshold is 0.40.

### 3. Automatic Fan Control

The Python controller applies the following logic:

- Person detected: publish `fan_on`.
- Person continues to be detected: keep the fan ON without repeatedly sending the same command.
- No person detected for three seconds: publish `fan_off`.
- Person returns: switch the fan ON again.

### 4. MQTT Communication

The Python application publishes control messages through HiveMQ.

**MQTT Configuration**

| Parameter | Value |
|---|---|
| Broker | broker.hivemq.com |
| Port | 1883 |
| Topic | `ssse/w4/mohammedzain/z7k29/cmd` |
| ON command | `fan_on` |
| OFF command | `fan_off` |

### 5. ESP32 Simulation

The ESP32 subscribes to the MQTT topic and processes incoming commands.

- `fan_on`: activates the simulated fan control outputs.
- `fan_off`: deactivates the simulated fan control outputs.

The firmware is available in `firmware/sketch.ino`.

**Note:** The ESP32 and fan are software-simulated. No physical fan, relay, or ESP32 hardware is connected to this implementation.

## Project Structure

```text
AI-Based-Automatic-Fan-Control/
│
├── firmware/
│   └── sketch.ino
│
├── screenshots/
│   ├── fan_on.png
│   ├── fan_off.png
│   ├── live_dashboard.png
│   └── yolo_detection.png
│
├── Week4_AutoFan_Control_Final.ipynb
├── requirements.txt
├── README.md
└── LICENSE
```

## Installation and Execution

### Requirements

- Python environment or Google Colab
- Internet connection
- Camera access
- Wokwi ESP32 simulation
- Required Python libraries

### Install Dependencies

Run the following in Google Colab:

```python
!pip install -q ultralytics paho-mqtt opencv-python-headless
```

### Run the Project

1. Open `Week4_AutoFan_Control_Final.ipynb` in Google Colab.
2. Install the required dependencies.
3. Configure the MQTT broker and project topic.
4. Initialize the camera and YOLOv8 model.
5. Start the ESP32 simulation in Wokwi.
6. Run the MQTT communication test.
7. Execute the continuous automatic fan-control cell.
8. Observe the camera preview, dashboard, and ESP32 Serial Monitor.

## Screenshots and Results

### YOLO Person Detection

![YOLO Detection](screenshots/yolo_detection.png)

### Fan ON State

![Fan ON](screenshots/fan_on.png)

### Fan OFF State

![Fan OFF](screenshots/fan_off.png)

### Live Monitoring Dashboard

![Live Dashboard](screenshots/live_dashboard.png)

## Results

The prototype demonstrates the integration of AI-based person detection with MQTT-based IoT control.

The system supports:

- Real-time person detection through a camera.
- Automatic fan activation when a person is detected.
- Automatic fan deactivation after three seconds without detection.
- MQTT-based communication between Python and the ESP32 simulation.
- Visual monitoring through a live dashboard.

## Limitations

- The fan and ESP32 are simulated rather than physically connected.
- The system requires an active internet connection for MQTT communication.
- Detection performance depends on camera quality, lighting, and model confidence.
- The project uses a public MQTT broker over unencrypted port 1883 and is intended for demonstration, not production deployment.

## Future Enhancements

- Integrate a physical ESP32 with a relay module and fan.
- Add temperature and humidity sensors.
- Implement secure MQTT authentication and encrypted communication.
- Introduce energy-consumption monitoring.
- Develop a standalone web-based monitoring dashboard.
- Optimize detection performance for low-power devices.

## Author

**Mohammed Zain Amjad**

GitHub: [MohammedZainAmjad](https://github.com/MohammedZainAmjad)

## License

This project is licensed under the MIT License. See the `LICENSE` file for details.
