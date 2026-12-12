# MQTT Communication

## Purpose

MQTT transfers sensor information from the Publisher ESP32 to the Subscriber ESP32 through a broker.

The project description identifies the public Mosquitto test broker:

- **Broker host:** `test.mosquitto.org`
- **Port in the draft firmware:** `1883`
- **Protocol:** MQTT over TCP
- **Communication pattern:** publish/subscribe

Port 1883 is generally plain MQTT without TLS. Do not send sensitive information through a public test broker.

## Publisher role

The Publisher ESP32:

1. Connects to the local Wi-Fi network.
2. Opens an MQTT connection to the broker.
3. Reads the sensor modules.
4. Serializes the readings into JSON.
5. Encrypts the JSON payload.
6. Publishes the encrypted message to the project topic.

## Subscriber role

The Subscriber ESP32:

1. Connects to a network with broker access.
2. Connects to the same MQTT broker.
3. Subscribes to the same topic used by the Publisher.
4. Receives encrypted messages.
5. Decrypts and parses the sensor data.
6. Updates the robot expression and servo behavior.

## Topic

The reconstructed code uses this topic pattern:

```text
eyesrobot/YOUR_DEVICE_ID/sensor/data
```

Replace `YOUR_DEVICE_ID` with a unique identifier. The Publisher and Subscriber must use exactly the same topic.

Because `test.mosquitto.org` is a public broker, other users may publish to or subscribe to public topics. Avoid generic topic names that could collide with other users' traffic.

## Example plaintext JSON structure

Illustrative payload before encryption:

```json
{
  "temperature": 29.0,
  "humidity": 55.0,
  "distance": 25.4,
  "motion": 1,
  "touch": 0,
  "vibration": 0,
  "sound": 1250,
  "light": 2100
}
```

These are example values, not recorded measurements from the original project.

## Reconstructed message format

```text
32_HEX_CHARACTER_IV:BASE64_CIPHERTEXT
```

- The IV is 16 bytes represented by 32 hexadecimal characters.
- The colon separates the IV from the Base64 ciphertext.
- The ciphertext contains the encrypted JSON data.

The Subscriber must use the same AES key, AES mode, padding behavior, and compatible AESLib implementation as the Publisher.

## Reliability considerations

The current firmware draft uses PubSubClient's default publish behavior: QoS 0 and no retained message. A more robust implementation should decide how to handle stale readings, duplicate or out-of-order messages, timestamps, sequence numbers, and reconnection backoff.

## Security considerations

The public test broker is suitable for demonstrations, not private or production deployments. MQTT on port 1883 does not provide TLS transport protection. AES-CBC encryption alone does not authenticate messages. A production design should use authenticated encryption (for example, AES-GCM where supported) or a correctly designed encrypt-then-MAC construction, plus broker authentication and TLS where available.
