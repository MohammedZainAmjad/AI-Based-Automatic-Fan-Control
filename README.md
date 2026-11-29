# AI-Based Automatic Fan Control System

An AI-powered automatic fan-control prototype using YOLO object detection, Python, MQTT communication, HiveMQ, and a software-simulated ESP32 controller.

## Project Overview

This project demonstrates an intelligent room-monitoring system that automatically controls a virtual fan based on human presence detected through a camera.

YOLO processes camera frames to identify people. Based on the detection result, Python publishes MQTT commands through HiveMQ. A virtual ESP32 MQTT subscriber receives these commands and updates the simulated fan state.

## Objectives

- Detect human presence using computer vision.
- Implement real-time object detection using YOLO.
- Establish MQTT communication using HiveMQ.
- Automate fan ON/OFF control based on human presence.
- Display system information through a monitoring dashboard.

## System Architecture

Camera → YOLO Object Detection → Python Controller → MQTT Publisher → HiveMQ Broker → Virtual ESP32 Subscriber → Virtual Fan

## Features

- Camera-based human detection.
- YOLOv8 object detection.
- MQTT-based communication.
- Automatic fan ON/OFF control.
- Three-second empty-room delay.
- Live monitoring dashboard.
- Detection confidence display.
- MQTT connection status monitoring.

## Technologies Used

| Technology | Purpose |
|---|---|
| Python | Main programming language |
| Google Colab | Development environment |
| YOLOv8 | Person detection |
| OpenCV | Camera frame processing |
| Paho MQTT | MQTT communication |
| HiveMQ | MQTT broker |
| Virtual ESP32 | Simulated IoT controller |
| HTML/CSS | Monitoring dashboard |

## Control Logic

| Condition | MQTT Command | Fan State |
|---|---|---|
| Person detected | `led` | ON |
| No person detected for 3 seconds | `off` | OFF |

The system avoids repeatedly publishing commands when the fan state has not changed.

## MQTT Configuration

- Broker: `broker.hivemq.com`
- Port: `1883`
- Topic format: `ssse/w4/{YOUR_NAME}/cmd`

Replace `{YOUR_NAME}` with your unique project identifier.

## Installation

Install the required Python packages:

```bash
pip install ultralytics opencv-python paho-mqtt
```

## Running the Project

1. Open the Google Colab notebook.
2. Install the required dependencies.
3. Configure the MQTT broker and unique topic.
4. Start the virtual ESP32 MQTT subscriber.
5. Initialize the camera and YOLO model.
6. Run the continuous automatic fan-control cell.
7. Monitor person detection and fan status through the dashboard.

## Testing and Results

The prototype was tested for both operating conditions:

- Person detected: MQTT `led` command received and virtual fan switched ON.
- Person absent: MQTT `off` command received and virtual fan switched OFF after the configured delay.

Successful MQTT communication and continuous YOLO-based control were demonstrated.

## Implementation Note

This project uses real camera-based object detection and MQTT communication through HiveMQ. The ESP32 and fan are software-simulated. No physical ESP32 board or fan motor was connected during testing.

## Future Enhancements

- Integration with



## Project Screenshots

### 1. YOLO Person Detection

![YOLO Person Detection](screenshots/yolo_detection.png)

### 2. Virtual Fan ON

![Virtual Fan ON](screenshots/fan_on.png)

### 3. Virtual Fan OFF

![Virtual Fan OFF](screenshots/fan_off.png)

### 4. Live Monitoring Dashboard

![Live Monitoring Dashboard](screenshots/live_dashboard.png)

## Demonstration

The system demonstrates automatic fan control using camera-based person detection and MQTT communication.

- When a person is detected, the virtual fan switches ON.
- When the room remains empty for 3 seconds, the virtual fan switches OFF.
- The monitoring dashboard displays the detection result, confidence, fan state, and MQTT connection status.



## Limitations

- The current implementation uses a virtual ESP32 and simulated fan rather than physical hardware.
- Person detection depends on camera visibility and lighting conditions.
- MQTT communication requires an active internet connection.
- The current implementation detects human presence within the camera's field of view, not throughout an entire room.
- The fan controller uses a fixed three-second empty-room delay.

## Future Scope

- Integrate a physical ESP32 with a relay module and fan.
- Implement multi-camera monitoring.
- Add energy consumption tracking.
- Improve detection reliability under varying lighting conditions.
- Store detection events and timestamps in a database.
- Develop a persistent web-based monitoring dashboard.

## Acknowledgements

- Ultralytics for the YOLO object detection framework.
- HiveMQ for the public MQTT broker.
- Google Colab for the cloud development environment.
- The open-source Python and computer vision community.

## Project Status

**Completed:** Software prototype, YOLO person detection, MQTT communication, virtual ESP32 control, and continuous automatic fan-control dashboard.

**Hardware integration:** Future work.
