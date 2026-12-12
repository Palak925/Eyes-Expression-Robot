# Working Explanation

## Project introduction

Eyes Expression Robot is an interactive robot concept built around two ESP32 DevKit V1 boards. It uses seven sensor modules to observe its environment and displays different eye expressions on an SH1106 OLED. Two SG90 servo motors provide pan and tilt movement.

The original physical project was completed, but the original source code was not retained. The firmware and explanations in this repository are being reconstructed from the known project configuration. The expression mapping and thresholds below are proposed behavior.

## Sensor functions

| Sensor | Model | Function |
|---|---|---|
| Temperature and humidity | DHT11 | Measures ambient temperature and relative humidity |
| Distance | HC-SR04 | Measures distance to an object |
| Motion | HC-SR501 | Detects movement using passive infrared sensing |
| Touch | TTP223 | Detects a touch input |
| Vibration | SW-420 | Detects vibration or mechanical disturbance |
| Sound | KY-038 | Provides sound-responsive analog/digital output, depending on module wiring |
| Light | LDR with LM393 | Detects light level; analog or comparator output depends on the connection used |

The gas sensor and buzzer are not part of the confirmed final hardware inventory.

## Publisher operation

The first ESP32 is the Publisher.

1. It initializes the sensor pins and DHT11.
2. It reads temperature and humidity.
3. It triggers the HC-SR04 and measures the echo pulse to estimate distance.
4. It reads the digital outputs from the PIR, touch, and vibration modules.
5. It reads the analog outputs from the sound and light modules.
6. It places the values into a JSON object.
7. It encrypts the JSON payload using the configured AESLib implementation.
8. It publishes the encrypted message to the MQTT topic.

## Subscriber operation

The second ESP32 is the Subscriber.

1. It initializes the SH1106 OLED over I2C.
2. It attaches the pan and tilt SG90 servos.
3. It connects to Wi-Fi and the MQTT broker.
4. It subscribes to the Publisher's topic.
5. When a message arrives, it extracts the IV and ciphertext.
6. It decrypts the message and parses the JSON.
7. It applies the expression decision rules.
8. It draws the selected eye expression on the OLED.
9. It commands the pan and tilt servos.

## Proposed expression rules

These rules are design choices for the reconstructed firmware, not verified records of the original robot's behavior.

| Condition | Proposed expression |
|---|---|
| Temperature at or above the configured threshold | Worried |
| Object detected within the configured distance | Curious |
| PIR motion detected | Surprised |
| Touch detected | Happy |
| Vibration detected | Alert |
| Sound reading above the configured threshold | Alert |
| Light reading below the configured threshold | Sleepy |
| No active condition | Normal |

The example code uses a priority order so that the first matching condition determines the expression. Numeric thresholds must be calibrated for the actual sensor modules and environment.

## Pan-tilt mechanism

The Subscriber controls two SG90 servos:

- **Pan:** horizontal movement.
- **Tilt:** vertical movement.

The draft behavior moves the head toward a nearby object or detected motion and returns it to a neutral position otherwise. The angles in the draft are illustrative and must be adjusted to the physical bracket's safe range.

## OLED expressions

The SH1106 OLED uses I2C communication. The reconstructed firmware includes drawing functions for normal, happy, surprised, curious, worried, alert, and sleepy eyes. These are simple graphic states; blinking, smooth transitions, and gaze tracking can be added separately.

## Complete working sequence

```text
Sensors
  |
  v
Publisher ESP32
  |
  v
Read sensor values
  |
  v
Create JSON
  |
  v
AES encryption
  |
  v
MQTT broker
  |
  v
Subscriber ESP32
  |
  v
AES decryption
  |
  v
JSON parsing
  |
  v
Expression decision logic
  |
  +------> SH1106 OLED eyes
  |
  +------> Pan and tilt servos
```

## Limitations and verification status

- The reconstructed firmware has not been hardware-tested.
- Proposed GPIO assignments must be checked against actual wiring.
- HC-SR04 ECHO requires level protection before connection to a 3.3 V ESP32 input.
- Servo power should come from a suitable external supply with common ground.
- Sensor thresholds require calibration.
- MQTT topic, encryption key, IV handling, AESLib version, and payload formatting must match on both boards.
- AES-CBC alone does not authenticate messages.
- The public Mosquitto test broker is not intended for sensitive production traffic.

This repository documents a reconstructed firmware implementation honestly. It should not claim successful hardware testing unless that testing is performed and recorded.
