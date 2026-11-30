
#include <WiFi.h>
#include <PubSubClient.h>

// =====================================
// WIFI CONFIGURATION
// =====================================

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";

// =====================================
// MQTT CONFIGURATION
// =====================================

const char* BROKER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char* TOPIC = "ssse/w4/mohammedzain/z7k29/cmd";

// =====================================
// ESP32 PIN CONFIGURATION
// =====================================

#define STEP_PIN 18
#define DIR_PIN 19
#define ENABLE_PIN 23
#define RELAY_PIN 25

WiFiClient espClient;
PubSubClient mqtt(espClient);

bool fanRunning = false;

unsigned long lastStepTime = 0;
const unsigned long STEP_INTERVAL = 1500;

// =====================================
// FAN CONTROL
// =====================================

void fanON() {
  fanRunning = true;

  digitalWrite(ENABLE_PIN, LOW);
  digitalWrite(DIR_PIN, HIGH);
  digitalWrite(RELAY_PIN, LOW);

  Serial.println("FAN ON");
  Serial.println("STEPPER MOTOR ROTATING");
  Serial.println("RELAY ON");
}

void fanOFF() {
  fanRunning = false;

  digitalWrite(ENABLE_PIN, HIGH);
  digitalWrite(RELAY_PIN, HIGH);

  Serial.println("FAN OFF");
  Serial.println("STEPPER MOTOR STOPPED");
  Serial.println("RELAY OFF");
}

// =====================================
// MQTT MESSAGE CALLBACK
// =====================================

void onMessage(char* topic, byte* payload, unsigned int length) {

  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  message.trim();

  Serial.print("Received: ");
  Serial.println(message);

  if (message == "fan_on") {
    fanON();
  }
  else if (message == "fan_off") {
    fanOFF();
  }
}

// =====================================
// WIFI CONNECTION
// =====================================

bool connectWiFi() {

  Serial.println("Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 30) {

    delay(500);
    Serial.print(".");

    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\nWiFi Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    return true;
  }

  Serial.println("\nWiFi connection failed!");
  return false;
}

// =====================================
// MQTT CONNECTION
// =====================================

void connectMQTT() {

  while (!mqtt.connected()) {

    Serial.println("Connecting to MQTT...");

    String clientID = "ESP32-FAN-";
    clientID += String((uint32_t)esp_random(), HEX);

    if (mqtt.connect(clientID.c_str())) {

      Serial.println("MQTT CONNECTED!");

      mqtt.subscribe(TOPIC);

      Serial.print("MQTT SUBSCRIBED: ");
      Serial.println(TOPIC);

      Serial.println("SMART FAN SYSTEM READY");
    }
    else {

      Serial.print("MQTT connection failed. State: ");
      Serial.println(mqtt.state());

      delay(3000);
    }
  }
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  fanOFF();

  if (!connectWiFi()) {
    return;
  }

  mqtt.setServer(BROKER, MQTT_PORT);
  mqtt.setCallback(onMessage);

  mqtt.setKeepAlive(60);
  mqtt.setSocketTimeout(5);

  Serial.println("Initializing MQTT...");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi disconnected. Reconnecting...");

    WiFi.reconnect();
    delay(500);

    return;
  }

  if (!mqtt.connected()) {
    connectMQTT();
  }

  mqtt.loop();

  // Simulated fan rotation using stepper pulses
  if (fanRunning) {

    unsigned long now = micros();

    if (now - lastStepTime >= STEP_INTERVAL) {

      lastStepTime = now;

      digitalWrite(STEP_PIN, HIGH);
      delayMicroseconds(5);
      digitalWrite(STEP_PIN, LOW);
    }
  }
}
