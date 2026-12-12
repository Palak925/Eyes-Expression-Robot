# 🤖 Eyes Expression Robot

An ESP32-based interactive robotic system that displays animated eye expressions based on environmental sensor readings. The project uses MQTT communication, AES encryption, OLED graphics and a pan-tilt servo mechanism.

## 📌 Project Overview

The Eyes Expression Robot is an IoT-based robotic system developed using two ESP32 DevKit V1 boards.

The system uses multiple sensors to collect environmental information. The first ESP32 acts as a **Publisher**, collecting sensor readings, encrypting the data using AES and transmitting it through MQTT.

The second ESP32 acts as a **Subscriber**, receiving and decrypting the sensor data, processing the readings and controlling the robot's eye expressions on an SH1106 OLED display. It also controls two SG90 servo motors for pan-tilt movement.

## ✨ Features

- Integration of seven different sensor modules.
- Dual ESP32 architecture.
- Wireless communication using MQTT protocol.
- AES encryption for sensor data transmission.
- Animated eye expressions using SH1106 OLED.
- Pan-tilt movement using two SG90 servo motors.
- Real-time environmental sensor monitoring.
- Sensor-based robot interaction.

## 🔧 Hardware Components

| No. | Component | Model | Quantity |
|---|---|---|---|
| 1 | Microcontroller | ESP32 DevKit V1 | 2 |
| 2 | Temperature and Humidity Sensor | DHT11 | 1 |
| 3 | Ultrasonic Sensor | HC-SR04 | 1 |
| 4 | PIR Motion Sensor | HC-SR501 | 1 |
| 5 | Touch Sensor | TTP223 | 1 |
| 6 | Vibration Sensor | SW-420 | 1 |
| 7 | Sound Sensor | KY-038 | 1 |
| 8 | Light Sensor | LDR with LM393 | 1 |
| 9 | OLED Display | SH1106 I2C | 1 |
| 10 | Servo Motors | SG90 | 2 |

## 💻 Software and Technologies

| Technology | Purpose |
|---|---|
| Arduino IDE | Firmware development |
| Embedded C++ | Programming language |
| ESP32 | Microcontroller platform |
| MQTT | Message communication |
| Mosquitto | MQTT broker |
| AESLib | Data encryption and decryption |
| JSON | Sensor data formatting |
| I2C | OLED communication |

### Libraries

- WiFi.h
- PubSubClient
- AESLib
- DHT sensor library
- Adafruit GFX Library
- Adafruit SH110X
- ESP32Servo
- ArduinoJson

## 🏗️ System Architecture

The system consists of two ESP32 development boards that communicate through an MQTT broker.

### 1. Publisher – ESP32 #1

The Publisher is responsible for collecting data from the connected sensors.

Main operations:

1. Initialize all sensor modules.
2. Read temperature and humidity using DHT11.
3. Measure distance using HC-SR04.
4. Detect motion using HC-SR501.
5. Detect touch using TTP223.
6. Detect vibration using SW-420.
7. Read sound intensity using KY-038.
8. Monitor light intensity using the LDR module.
9. Convert sensor readings into JSON format.
10. Encrypt the data using AES.
11. Publish encrypted messages through MQTT.

### 2. Subscriber – ESP32 #2

The Subscriber receives the encrypted sensor information and controls the robotic system.

Main operations:

1. Connect to the MQTT broker.
2. Subscribe to the sensor data topic.
3. Receive encrypted messages.
4. Decrypt the data using AES.
5. Extract sensor readings from JSON.
6. Process sensor conditions.
7. Generate appropriate eye expressions.
8. Control the SH1106 OLED display.
9. Control pan and tilt servo motors.

## 📡 MQTT Communication

The project uses the Mosquitto MQTT broker for communication between both ESP32 boards.

**Broker Details:**

- Broker: `test.mosquitto.org`
- Protocol: MQTT
- Port: `1883`
- Communication: Publish / Subscribe

**MQTT Topic:**

```text
eyesrobot/YOUR_DEVICE_ID/sensor/data
```

The Publisher sends encrypted sensor data to this topic, and the Subscriber receives messages by subscribing to the same topic.

## 🔐 AES Encryption

AES encryption is used to protect sensor data during communication.

The Publisher encrypts the JSON sensor payload using AES-128 CBC before publishing it through MQTT.

The Subscriber receives the encrypted message and performs the decryption using the shared AES key and initialization vector (IV).

**Encryption workflow:**

```text
Sensor Readings
      |
      v
JSON Formatting
      |
      v
AES Encryption
      |
      v
MQTT Publishing
      |
      v
MQTT Subscription
      |
      v
AES Decryption
      |
      v
JSON Parsing
      |
      v
Robot Processing
```

Note: AES-CBC encryption alone does not provide message authentication. This implementation is a reconstructed prototype and requires authenticated encryption for production use.

## 👀 Robot Expression System

The robot uses an SH1106 OLED display to display animated eye expressions.

The reconstructed expression logic includes:

| Sensor Condition | Proposed Expression |
|---|---|
| Touch detected | Happy Eyes |
| Human motion detected | Surprised Eyes |
| Nearby object detected | Curious Eyes |
| High temperature | Worried Eyes |
| Vibration detected | Alert Eyes |
| Loud sound detected | Alert Eyes |
| Low light detected | Sleepy Eyes |
| No detected activity | Normal Eyes |

These expression mappings and thresholds are proposed software behavior, not verified original settings.

## ⚙️ Pan-Tilt Mechanism

The robot uses two SG90 servo motors.

- **Pan Servo:** Controls horizontal movement (left and right).
- **Tilt Servo:** Controls vertical movement (up and down).

The servo motors are controlled by the second ESP32 based on the reconstructed robot decision logic.

## 🔄 Working Principle

1. The sensor ESP32 collects environmental readings.
2. Sensor values are formatted into JSON.
3. The JSON payload is encrypted using AES.
4. The encrypted message is published to the Mosquitto MQTT broker.
5. The robot ESP32 receives the encrypted message.
6. The Subscriber decrypts and parses the data.
7. The robot processes the sensor readings.
8. Appropriate eye expressions are displayed on the OLED.
9. The pan-tilt mechanism responds according to the programmed conditions.

## 📂 Project Structure

```text
Eyes-Expression-Robot/
│
├── Publisher/
│   └── Publisher.ino
│
├── Subscriber/
│   └── Subscriber.ino
│
├── documentation/
│   ├── System_Architecture.md
│   ├── MQTT_Communication.md
│   ├── AES_Encryption.md
│   └── Working_Explanation.md
│
├── media/
│   ├── images/
│   └── demo_video.md
│
└── README.md
```

## 🚀 Development Environment

The firmware is developed using Arduino IDE and the ESP32 Arduino framework.

The reconstructed source code is organized into two independent programs:

- `Publisher.ino`
- `Subscriber.ino`

Wi-Fi credentials, MQTT topic and encryption configuration must be set consistently in both programs.

## 🎥 Project Demonstration

Project photographs and demonstration video will be added to the `media` folder.

## 📚 Learning Outcomes

This project provided practical experience in:

- ESP32 programming and embedded systems.
- Sensor integration and data acquisition.
- MQTT protocol and IoT communication.
- AES encryption and secure data transfer concepts.
- OLED graphics and animated expressions.
- Servo motor control.
- Wireless communication between microcontrollers.

## ⚠️ Project Status

The original physical hardware project was completed previously. The source code is being reconstructed because the original code files and GitHub repository were not retained.

The current repository contains a reconstructed software implementation based on the project architecture and hardware configuration. The reconstructed firmware has not been hardware-tested.

## 👥 Contributors

- Palak Thakkar
- Saryesh
- Shounak

---

**Project:** Eyes Expression Robot  
**Platform:** ESP32  
**Communication:** MQTT  
**Encryption:** AES  
**Display:** SH1106 OLED  
**Development:** Arduino IDE
