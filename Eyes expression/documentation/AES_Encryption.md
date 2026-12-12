# AES Encryption

## Purpose

The reconstructed communication design encrypts sensor JSON before the Publisher sends it through MQTT. The Subscriber decrypts the message before parsing the JSON.

The project history identifies AESLib as the library used in the original project. The current firmware is a reconstruction and must be checked against the exact AESLib fork and version selected for the build.

## Proposed algorithm

The draft firmware is written around:

- AES key size: 128 bits
- AES mode: CBC
- Key length: 16 bytes
- Initialization vector (IV): 16 bytes
- Ciphertext transport encoding: Base64
- Message envelope: hexadecimal IV, colon, Base64 ciphertext

The exact AESLib API, padding behavior, and output-length semantics depend on the installed library version. They must be verified against that library's documentation before the code is considered build-ready.

## Encryption flow

1. The Publisher serializes sensor readings into JSON text.
2. It generates a 16-byte IV.
3. It encrypts the JSON using AES-128-CBC and the shared key.
4. It Base64-encodes the ciphertext using the AESLib helper.
5. It converts the original IV to a 32-character hexadecimal string.
6. It sends `IV:ciphertext` through MQTT.

## Decryption flow

1. The Subscriber receives the MQTT message.
2. It parses the 32-character IV field into 16 bytes.
3. It Base64-decodes and decrypts the ciphertext using the same key and IV.
4. It validates that the decrypted plaintext can be parsed as JSON.
5. It uses the sensor fields to select the robot behavior.

## IV handling

CBC mode requires an IV. The IV is not secret and can be sent with the ciphertext, but it must be fresh and unpredictable for each encryption operation.

Some AES library functions modify the IV buffer while processing. The Publisher should preserve the original IV before passing a working copy to the encryption function. The Subscriber should likewise use a working copy if the decryption API modifies its IV argument.

## Key management

The example key in development code is only a placeholder. Never publish a real shared secret in a public GitHub repository.

- Do not commit real Wi-Fi credentials.
- Do not commit a production AES key.
- Use placeholders in example code.
- Keep private configuration out of the repository.
- If a real key has already been committed publicly, treat it as compromised and rotate it.

## Important security limitation

AES-CBC provides confidentiality but does not provide message authentication or integrity. An attacker may be able to modify ciphertext without reliable detection.

For production communication, use authenticated encryption such as AES-GCM, if supported by the selected ESP32 cryptographic implementation. Alternatively, use a carefully designed encrypt-then-MAC scheme with independent keys. Do not invent a custom cryptographic protocol.

The public Mosquitto test broker and plain MQTT port 1883 should be treated as demonstration infrastructure, not a secure production environment.

## Documentation status

This document describes the intended reconstructed design. The exact AESLib version, function signatures, padding, buffer sizing, and end-to-end compatibility between Publisher and Subscriber remain to be verified. The current code should not be described as cryptographically validated or hardware-tested.
