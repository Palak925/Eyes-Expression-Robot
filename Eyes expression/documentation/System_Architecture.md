# System Architecture

## Project overview

Eyes Expression Robot is an ESP32-based interactive robot that uses environmental sensors, MQTT messaging, an OLED display, and a pan-tilt mechanism.

The reconstructed design uses two ESP32 DevKit V1 boards:

- **Publisher ESP32:** reads sensor modules, formats readings as JSON, encrypts the payload, and publishes it through MQTT.
- **Subscriber ESP32:** receives the encrypted payload, decrypts and parses it, selects an expression, updates the OLED, and controls the pan-tilt servos.

> **Reconstruction note:** The original source files were not retained. This architecture is reconstructed from the confirmed hardware and project description. Pin assignments, expression thresholds, and some software choices are proposed rather than recovered from the original firmware.

## Hardware inventory

| Component | Model | Quantity | Intended role |
|---|---|---:|---|
| Microcontroller | ESP32 DevKit V1 | 2 | Publisher and Subscriber |
| Temperature/humidity sensor | DHT11 | 1 | Temperature and relative humidity |
| Ultrasonic sensor | HC-SR04 | 1 | Distance measurement |
| PIR motion sensor | HC-SR501 | 1 | Motion detection |
| Touch sensor | TTP223 | 1 | Touch detection |
| Vibration sensor | SW-420 | 1 | Vibration detection |
| Sound sensor | KY-038 | 1 | Sound-level indication |
| Light sensor module | LDR with LM393 | 1 | Light-level indication |
| OLED display | SH1106, I2C | 1 | Animated eye expressions |
| Servo motor | SG90 | 2 | Pan and tilt movement |

There is no gas sensor and no buzzer in the confirmed hardware inventory.

## Logical architecture

```text
+------------------------------------+
| ESP32 DevKit V1 - Publisher        |
|                                    |
| DHT11, HC-SR04, HC-SR501            |
| TTP223, SW-420, KY-038, LDR         |
|                                    |
| Read sensors -> JSON -> AES        |
+------------------+-----------------+
                   |
                   | MQTT publish
                   v
       +--------------------------+
       | Mosquitto MQTT broker    |
       | test.mosquitto.org       |
       +------------+-------------+
                    |
                    | MQTT subscribe
                    v
+-------------------+----------------+
| ESP32 DevKit V1 - Subscriber       |
|                                    |
| MQTT receive -> AES decrypt        |
| -> JSON parse -> expression logic  |
|                                    |
| SH1106 OLED + two SG90 servos      |
+------------------------------------+
```

## Data flow

1. The Publisher reads the seven sensor modules.
2. It creates a JSON object containing temperature, humidity, distance, motion, touch, vibration, sound, and light readings.
3. The JSON text is encrypted using the configured AESLib implementation.
4. The Publisher sends the encrypted message to the configured MQTT topic.
5. The Subscriber receives the message and separates the initialization vector (IV) from the ciphertext.
6. The Subscriber decrypts the ciphertext and parses the JSON.
7. The Subscriber applies the configured expression rules.
8. The OLED displays the selected expression and the servos move according to the programmed conditions.

## Proposed pin assignment

The following pins are a proposed mapping for documentation and must be checked against the actual wiring before being treated as the original pinout.

### Publisher ESP32

| Signal | Proposed GPIO |
|---|---:|
| DHT11 data | 4 |
| HC-SR04 TRIG | 18 |
| HC-SR04 ECHO | 19 |
| HC-SR501 OUT | 23 |
| TTP223 OUT | 22 |
| SW-420 DO | 21 |
| KY-038 AO | 35 |
| LDR module AO | 34 |

### Subscriber ESP32

| Signal | Proposed GPIO |
|---|---:|
| SH1106 SDA | 21 |
| SH1106 SCL | 22 |
| Pan servo signal | 25 |
| Tilt servo signal | 26 |

## Electrical and implementation cautions

- ESP32 GPIO pins are not 5 V tolerant.
- The HC-SR04 ECHO output is commonly 5 V. Use a suitable voltage divider or level shifter before connecting it to an ESP32 input.
- SG90 servos should normally use a suitable external 5 V supply. Connect the supply ground to the Subscriber ESP32 ground.
- Check the exact LDR and KY-038 module outputs and their voltage levels.
- GPIO34 and GPIO35 are input-only pins and are suitable for analog input on the Publisher board.
- The proposed OLED address is `0x3C`; confirm the actual module address if the hardware is tested.

## Project status

This repository documents a reconstructed software implementation. The firmware has not been hardware-tested. Pin mappings, thresholds, library compatibility, and timing behavior require verification before claiming a working build.
