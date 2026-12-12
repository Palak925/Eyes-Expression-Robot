
/*
  PROJECT: Eyes Expression Robot
  FILE: Subscriber.ino
  BOARD: ESP32 DevKit V1

  FUNCTIONS:
  1. Connect to WiFi.
  2. Connect to Mosquitto MQTT broker.
  3. Subscribe to encrypted sensor data.
  4. Decrypt messages using AESLib.
  5. Extract sensor readings from JSON.
  6. Select robot expressions.
  7. Display expressions on SH1106 OLED.
  8. Control pan and tilt servo motors.
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <AESLib.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <ESP32Servo.h>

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

const char* MQTT_TOPIC =
    "eyesrobot/YOUR_DEVICE_ID/sensor/data";

// ==================================================
// 3. OLED CONFIGURATION
// ==================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_ADDRESS 0x3C

Adafruit_SH1106G display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);

// ==================================================
// 4. SERVO CONFIGURATION
// ==================================================

#define PAN_PIN 25
#define TILT_PIN 26

Servo panServo;
Servo tiltServo;

// ==================================================
// 5. WIFI AND MQTT OBJECTS
// ==================================================

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// ==================================================
// 6. AES CONFIGURATION
// ==================================================

AESLib aesLib;

byte aesKey[16] = {
  0x21, 0x32, 0x43, 0x54,
  0x65, 0x76, 0x87, 0x98,
  0xA9, 0xBA, 0xCB, 0xDC,
  0xED, 0xFE, 0x10, 0x20
};

// ==================================================
// 7. SENSOR DATA VARIABLES
// ==================================================

float temperature = 0;
float humidity = 0;
float distance = -1;

int motion = 0;
int touch = 0;
int vibration = 0;

int sound = 0;
int light = 0;

// ==================================================
// 8. ROBOT EXPRESSION ENUM
// ==================================================

enum Expression
{
  NORMAL,
  HAPPY,
  SURPRISED,
  CURIOUS,
  WORRIED,
  ALERT,
  SLEEPY
};

Expression currentExpression = NORMAL;

// ==================================================
// 9. WIFI CONNECTION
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

  Serial.println("\nWiFi Connected");
}

// ==================================================
// 10. MQTT CONNECTION
// ==================================================

void connectMQTT()
{
  while (!mqttClient.connected())
  {
    String clientID = "EyesRobotSubscriber-";

    clientID +=
        String((uint32_t)ESP.getEfuseMac(), HEX);

    Serial.println("Connecting to MQTT...");

    if (mqttClient.connect(clientID.c_str()))
    {
      Serial.println("MQTT Connected");

      mqttClient.subscribe(MQTT_TOPIC);

      Serial.println("Subscribed to sensor topic");
    }
    else
    {
      Serial.print("MQTT Failed: ");
      Serial.println(mqttClient.state());

      delay(2000);
    }
  }
}

// ==================================================
// 11. HEX STRING TO IV
// ==================================================

bool hexToIV(const char* hex, byte iv[16])
{
  if (strlen(hex) != 32)
    return false;

  for (int i = 0; i < 16; i++)
  {
    char byteString[3];

    byteString[0] = hex[i * 2];
    byteString[1] = hex[i * 2 + 1];
    byteString[2] = '\0';

    char* endPtr;

    unsigned long value =
        strtoul(byteString, &endPtr, 16);

    if (*endPtr != '\0')
      return false;

    iv[i] = (byte)value;
  }

  return true;
}

// ==================================================
// 12. AES DECRYPTION
// ==================================================

bool decryptData(
    const char* encryptedMessage,
    char* decryptedData,
    size_t outputSize)
{
  String message = String(encryptedMessage);

  int separator = message.indexOf(':');

  if (separator != 32)
    return false;

  String ivString = message.substring(0, separator);

  String cipherText = message.substring(separator + 1);

  byte iv[16];
  byte workingIV[16];

  if (!hexToIV(ivString.c_str(), iv))
    return false;

  memcpy(workingIV, iv, 16);

  if (cipherText.length() == 0)
    return false;

  if (cipherText.length() >= 512)
    return false;

  char cipherBuffer[512];

  memset(cipherBuffer, 0, sizeof(cipherBuffer));

  cipherText.toCharArray(
      cipherBuffer,
      sizeof(cipherBuffer)
  );

  memset(decryptedData, 0, outputSize);

  uint16_t decryptedLength = aesLib.decrypt64(
      cipherBuffer,
      cipherText.length(),
      decryptedData,
      aesKey,
      128,
      workingIV
  );

  if (decryptedLength == 0 ||
      decryptedLength >= outputSize)
  {
    return false;
  }

  decryptedData[decryptedLength] = '\0';

  return true;
}

// ==================================================
// 13. EXTRACT JSON SENSOR DATA
// ==================================================

bool parseSensorData(const char* jsonData)
{
  StaticJsonDocument<256> doc;

  DeserializationError error =
      deserializeJson(doc, jsonData);

  if (error)
  {
    Serial.println("JSON Parsing Failed");

    return false;
  }

  temperature =
      doc["temperature"].isNull()
      ? -999
      : doc["temperature"].as<float>();

  humidity =
      doc["humidity"].isNull()
      ? -999
      : doc["humidity"].as<float>();

  distance =
      doc["distance"].isNull()
      ? -1
      : doc["distance"].as<float>();

  motion = doc["motion"] | 0;
  touch = doc["touch"] | 0;
  vibration = doc["vibration"] | 0;

  sound = doc["sound"] | 0;
  light = doc["light"] | 0;

  return true;
}

// ==================================================
// 14. DISPLAY NORMAL EYES
// ==================================================

void drawNormalEyes()
{
  display.clearDisplay();

  display.fillRoundRect(
      20, 20, 35, 28, 12, SH110X_WHITE
  );

  display.fillRoundRect(
      73, 20, 35, 28, 12, SH110X_WHITE
  );

  display.fillCircle(37, 34, 6, SH110X_BLACK);
  display.fillCircle(90, 34, 6, SH110X_BLACK);

  display.display();
}

// ==================================================
// 15. DISPLAY HAPPY EYES
// ==================================================

void drawHappyEyes()
{
  display.clearDisplay();

  display.drawArc(
      25, 35, 18, 10, 180, 360, SH110X_WHITE
  );

  display.drawArc(
      78, 35, 18, 10, 180, 360, SH110X_WHITE
  );

  display.drawLine(20, 36, 55, 36, SH110X_WHITE);
  display.drawLine(73, 36, 108, 36, SH110X_WHITE);

  display.display();
}

// ==================================================
// 16. DISPLAY SURPRISED EYES
// ==================================================

void drawSurprisedEyes()
{
  display.clearDisplay();

  display.drawCircle(38, 32, 15, SH110X_WHITE);
  display.drawCircle(90, 32, 15, SH110X_WHITE);

  display.fillCircle(38, 32, 6, SH110X_WHITE);
  display.fillCircle(90, 32, 6, SH110X_WHITE);

  display.display();
}

// ==================================================
// 17. DISPLAY CURIOUS EYES
// ==================================================

void drawCuriousEyes()
{
  display.clearDisplay();

  display.fillRoundRect(
      20, 18, 35, 34, 15, SH110X_WHITE
  );

  display.fillRoundRect(
      73, 25, 35, 25, 12, SH110X_WHITE
  );

  display.fillCircle(37, 34, 6, SH110X_BLACK);
  display.fillCircle(90, 37, 5, SH110X_BLACK);

  display.display();
}

// ==================================================
// 18. DISPLAY WORRIED EYES
// ==================================================

void drawWorriedEyes()
{
  display.clearDisplay();

  display.fillRoundRect(
      20, 25, 35, 25, 10, SH110X_WHITE
  );

  display.fillRoundRect(
      73, 25, 35, 25, 10, SH110X_WHITE
  );

  display.drawLine(20, 18, 55, 25, SH110X_WHITE);
  display.drawLine(73, 25, 108, 18, SH110X_WHITE);

  display.fillCircle(37, 36, 5, SH110X_BLACK);
  display.fillCircle(90, 36, 5, SH110X_BLACK);

  display.display();
}

// ==================================================
// 19. DISPLAY ALERT EYES
// ==================================================

void drawAlertEyes()
{
  display.clearDisplay();

  display.drawRoundRect(
      18, 17, 40, 34, 7, SH110X_WHITE
  );

  display.drawRoundRect(
      70, 17, 40, 34, 7, SH110X_WHITE
  );

  display.fillCircle(38, 34, 7, SH110X_WHITE);
  display.fillCircle(90, 34, 7, SH110X_WHITE);

  display.display();
}

// ==================================================
// 20. DISPLAY SLEEPY EYES
// ==================================================

void drawSleepyEyes()
{
  display.clearDisplay();

  display.fillRoundRect(
      20, 30, 35, 12, 6, SH110X_WHITE
  );

  display.fillRoundRect(
      73, 30, 35, 12, 6, SH110X_WHITE
  );

  display.display();
}

// ==================================================
// 21. UPDATE OLED EXPRESSION
// ==================================================

void updateExpression()
{
  switch (currentExpression)
  {
    case HAPPY:
      drawHappyEyes();
      break;

    case SURPRISED:
      drawSurprisedEyes();
      break;

    case CURIOUS:
      drawCuriousEyes();
      break;

    case WORRIED:
      drawWorriedEyes();
      break;

    case ALERT:
      drawAlertEyes();
      break;

    case SLEEPY:
      drawSleepyEyes();
      break;

    default:
      drawNormalEyes();
      break;
  }
}

// ==================================================
// 22. SENSOR DECISION LOGIC
// ==================================================

void processSensorData()
{
  // Gas sensor was not used in this project.
  // No gas warning logic is included.

  // High temperature
  if (temperature >= 38)
  {
    currentExpression = WORRIED;
  }

  // Nearby object
  else if (distance > 0 && distance <= 20)
  {
    currentExpression = CURIOUS;
  }

  // Human motion
  else if (motion == HIGH)
  {
    currentExpression = SURPRISED;
  }

  // Touch
  else if (touch == HIGH)
  {
    currentExpression = HAPPY;
  }

  // Vibration
  else if (vibration == HIGH)
  {
    currentExpression = ALERT;
  }

  // Loud sound (provisional threshold)
  else if (sound >= 2500)
  {
    currentExpression = ALERT;
  }

  // Low light (provisional threshold)
  else if (light <= 1000)
  {
    currentExpression = SLEEPY;
  }

  else
  {
    currentExpression = NORMAL;
  }

  updateExpression();
}

// ==================================================
// 23. PAN-TILT SERVO CONTROL
// ==================================================

void controlPanTilt()
{
  if (distance > 0 && distance <= 20)
  {
    panServo.write(110);
    tiltServo.write(80);
  }
  else if (motion == HIGH)
  {
    panServo.write(70);
    tiltServo.write(90);
  }
  else
  {
    panServo.write(90);
    tiltServo.write(90);
  }
}

// ==================================================
// 24. MQTT CALLBACK
// ==================================================

void mqttCallback(
    char* topic,
    byte* payload,
    unsigned int length)
{
  Serial.println();
  Serial.println("MQTT MESSAGE RECEIVED");

  char encryptedMessage[1024];

  if (length >= sizeof(encryptedMessage))
  {
    Serial.println("Message Too Large");
    return;
  }

  memcpy(encryptedMessage, payload, length);

  encryptedMessage[length] = '\0';

  char decryptedData[512] = {0};

  if (!decryptData(
        encryptedMessage,
        decryptedData,
        sizeof(decryptedData)))
  {
    Serial.println("AES Decryption Failed");
    return;
  }

  Serial.println("Decrypted Sensor Data:");
  Serial.println(decryptedData);

  if (parseSensorData(decryptedData))
  {
    Serial.println("Sensor Data Parsed");

    processSensorData();

    controlPanTilt();
  }
}

// ==================================================
// 25. SETUP
// ==================================================

void setup()
{
  Serial.begin(115200);

  // Initialize I2C OLED
  Wire.begin(21, 22);

  if (!display.begin(OLED_ADDRESS, true))
  {
    Serial.println("OLED Initialization Failed");
  }
  else
  {
    drawNormalEyes();
  }

  // Initialize servo motors
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);

  panServo.setPeriodHertz(50);
  tiltServo.setPeriodHertz(50);

  panServo.attach(PAN_PIN, 500, 2400);
  tiltServo.attach(TILT_PIN, 500, 2400);

  panServo.write(90);
  tiltServo.write(90);

  // Connect WiFi
  connectWiFi();

  // Configure MQTT
  mqttClient.setServer(
    MQTT_SERVER,
    MQTT_PORT
  );

  mqttClient.setCallback(mqttCallback);

  mqttClient.setBufferSize(1024);

  // Connect MQTT
  connectMQTT();

  Serial.println();
  Serial.println("================================");
  Serial.println("EYES EXPRESSION ROBOT");
  Serial.println("SUBSCRIBER INITIALIZED");
  Serial.println("================================");
}

// ==================================================
// 26. MAIN LOOP
// ==================================================

void loop()
{
  if (WiFi.status() != WL_CONNECTED)
  {
    connectWiFi();
  }

  if (!mqttClient.connected())
  {
    connectMQTT();
  }

  mqttClient.loop();
}
