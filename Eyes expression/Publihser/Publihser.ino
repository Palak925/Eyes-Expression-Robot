
/*
  PROJECT: Eyes Expression Robot
  FILE: Publisher.ino
  BOARD: ESP32 DevKit V1

  FUNCTIONS:
  1. Read seven sensor modules.
  2. Connect to WiFi.
  3. Connect to Mosquitto MQTT broker.
  4. Create JSON sensor payload.
  5. Encrypt payload using AES-128 CBC.
  6. Publish encrypted payload through MQTT.
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>
#include <AESLib.h>
#include <esp_system.h>

// ==================================================
// 1. WIFI CONFIGURATION
// ==================================================

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ==================================================
// 2. MQTT CONFIGURATION
// ==================================================

const char* MQTT_SERVER = "test.mosquitto.org";
const int MQTT_PORT = 1883;

// Replace with a unique project identifier.
// Use exactly the same topic in Subscriber.ino.
const char* MQTT_TOPIC =
    "eyesrobot/YOUR_DEVICE_ID/sensor/data";

// ==================================================
// 3. SENSOR PIN CONFIGURATION
// ==================================================

#define DHT_PIN 4
#define DHT_TYPE DHT11

#define TRIG_PIN 18
#define ECHO_PIN 19

#define PIR_PIN 23
#define TOUCH_PIN 22
#define VIBRATION_PIN 21

#define SOUND_PIN 35
#define LDR_PIN 34

DHT dht(DHT_PIN, DHT_TYPE);

// ==================================================
// 4. WIFI AND MQTT OBJECTS
// ==================================================

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// ==================================================
// 5. AES ENCRYPTION CONFIGURATION
// ==================================================

AESLib aesLib;

// AES-128 key: 16 bytes
// Demonstration key only.
// Replace with a securely provisioned shared key.

byte aesKey[16] = {
  0x21, 0x32, 0x43, 0x54,
  0x65, 0x76, 0x87, 0x98,
  0xA9, 0xBA, 0xCB, 0xDC,
  0xED, 0xFE, 0x10, 0x20
};

// ==================================================
// 6. TIMING CONFIGURATION
// ==================================================

unsigned long previousPublishTime = 0;

const unsigned long publishInterval = 2000;

// ==================================================
// 7. CONNECT TO WIFI
// ==================================================

void connectWiFi()
{
  WiFi.mode(WIFI_STA);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// ==================================================
// 8. CONNECT TO MQTT BROKER
// ==================================================

void connectMQTT()
{
  while (!mqttClient.connected())
  {
    String clientID = "EyesRobotPublisher-";

    clientID +=
        String((uint32_t)ESP.getEfuseMac(), HEX);

    Serial.println("Connecting to MQTT Broker...");

    if (mqttClient.connect(clientID.c_str()))
    {
      Serial.println("MQTT Connected");
    }
    else
    {
      Serial.print("MQTT Connection Failed: ");

      Serial.println(mqttClient.state());

      delay(2000);
    }
  }
}

// ==================================================
// 9. READ ULTRASONIC SENSOR
// ==================================================

float readDistance()
{
  digitalWrite(TRIG_PIN, LOW);

  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);

  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0)
  {
    return -1.0;
  }

  float distance =
      (duration * 0.0343) / 2.0;

  return distance;
}

// ==================================================
// 10. READ ALL SENSOR DATA
// ==================================================

String readSensors()
{
  float temperature = dht.readTemperature();

  float humidity = dht.readHumidity();

  float distance = readDistance();

  int motion = digitalRead(PIR_PIN);

  int touch = digitalRead(TOUCH_PIN);

  int vibration = digitalRead(VIBRATION_PIN);

  int sound = analogRead(SOUND_PIN);

  int light = analogRead(LDR_PIN);

  // Create JSON document
  StaticJsonDocument<256> doc;

  // DHT11 readings
  if (isnan(temperature))
  {
    doc["temperature"] = nullptr;
  }
  else
  {
    doc["temperature"] = temperature;
  }

  if (isnan(humidity))
  {
    doc["humidity"] = nullptr;
  }
  else
  {
    doc["humidity"] = humidity;
  }

  // Ultrasonic distance
  if (distance < 0)
  {
    doc["distance"] = nullptr;
  }
  else
  {
    doc["distance"] = distance;
  }

  // Digital sensors
  doc["motion"] = motion;
  doc["touch"] = touch;
  doc["vibration"] = vibration;

  // Analog sensors
  doc["sound"] = sound;
  doc["light"] = light;

  String payload;

  serializeJson(doc, payload);

  Serial.println();
  Serial.println("SENSOR DATA");

  Serial.println(payload);

  return payload;
}

// ==================================================
// 11. GENERATE INITIALIZATION VECTOR
// ==================================================

void generateIV(byte iv[16])
{
  for (int i = 0; i < 16; i += 4)
  {
    uint32_t randomValue = esp_random();

    memcpy(iv + i, &randomValue, 4);
  }
}

// ==================================================
// 12. CONVERT IV TO HEXADECIMAL
// ==================================================

String ivToHex(byte iv[16])
{
  char hexString[33];

  for (int i = 0; i < 16; i++)
  {
    sprintf(
      hexString + (i * 2),
      "%02X",
      iv[i]
    );
  }

  hexString[32] = '\0';

  return String(hexString);
}

// ==================================================
// 13. AES-128 ENCRYPTION
// ==================================================

String encryptData(String plainText)
{
  byte iv[16];

  generateIV(iv);

  // Allocate sufficient space for Base64 ciphertext.
  char encryptedData[512] = {0};

  aesLib.encrypt64(
    (const byte*)plainText.c_str(),
    plainText.length(),
    encryptedData,
    aesKey,
    128,
    iv
  );

  // Message format:
  // 32-character IV : Base64 ciphertext

  String encryptedMessage =
      ivToHex(iv) + ":" + String(encryptedData);

  return encryptedMessage;
}

// ==================================================
// 14. PUBLISH ENCRYPTED SENSOR DATA
// ==================================================

void publishSensorData()
{
  String sensorData = readSensors();

  String encryptedData = encryptData(sensorData);

  Serial.println();
  Serial.println("ENCRYPTED MQTT MESSAGE");

  Serial.println(encryptedData);

  if (mqttClient.publish(
        MQTT_TOPIC,
        encryptedData.c_str()))
  {
    Serial.println("Message Published Successfully");
  }
  else
  {
    Serial.println("MQTT Publish Failed");
  }
}

// ==================================================
// 15. SETUP
// ==================================================

void setup()
{
  Serial.begin(115200);

  // Initialize DHT11
  dht.begin();

  // Configure sensor pins
  pinMode(TRIG_PIN, OUTPUT);

  pinMode(ECHO_PIN, INPUT);

  pinMode(PIR_PIN, INPUT);

  pinMode(TOUCH_PIN, INPUT);

  pinMode(VIBRATION_PIN, INPUT);

  // Connect WiFi
  connectWiFi();

  // Configure MQTT
  mqttClient.setServer(
    MQTT_SERVER,
    MQTT_PORT
  );

  // Allow larger encrypted MQTT messages
  mqttClient.setBufferSize(1024);

  // Connect to MQTT
  connectMQTT();

  Serial.println();
  Serial.println("================================");
  Serial.println("EYES EXPRESSION ROBOT");
  Serial.println("PUBLISHER INITIALIZED");
  Serial.println("================================");
}

// ==================================================
// 16. MAIN LOOP
// ==================================================

void loop()
{
  // Maintain WiFi connection
  if (WiFi.status() != WL_CONNECTED)
  {
    connectWiFi();
  }

  // Maintain MQTT connection
  if (!mqttClient.connected())
  {
    connectMQTT();
  }

  // Process MQTT client
  mqttClient.loop();

  // Publish sensor data periodically
  if (millis() - previousPublishTime >=
      publishInterval)
  {
    previousPublishTime = millis();

    publishSensorData();
  }
}
