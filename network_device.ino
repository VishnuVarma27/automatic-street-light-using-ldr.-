
#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

const char* MQTT_SERVER = "test.mosquitto.org";
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC = "upstartinterns/task03/light";

const int LDR_PIN = 34;

const unsigned long SENSOR_INTERVAL = 2000;
const unsigned long RETRY_INTERVAL = 5000;

WiFiClient espClient;
PubSubClient mqtt(espClient);

unsigned long lastSensorTime = 0;
unsigned long lastRetryTime = 0;

int readings[20];
int head = 0;
int tail = 0;
int count = 0;

void saveReading(int value) {
  if (count == 20) {
    head = (head + 1) % 20;
    count--;
  }

  readings[tail] = value;
  tail = (tail + 1) % 20;
  count++;

  Serial.println("Reading stored in offline buffer");
}

void connectWiFi() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.println("Connecting to WiFi...");
  }
}

void connectMQTT() {
  if (WiFi.status() == WL_CONNECTED && !mqtt.connected()) {
    if (mqtt.connect("ESP32_Task03_Device")) {
      Serial.println("MQTT connected!");
    }
  }
}

void publishReadings() {
  if (mqtt.connected() && count > 0) {
    int value = readings[head];

    char message[20];
    snprintf(message, sizeof(message), "%d", value);

    if (mqtt.publish(MQTT_TOPIC, message)) {
      Serial.print("Published: ");
      Serial.println(value);

      head = (head + 1) % 20;
      count--;
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LDR_PIN, INPUT);
  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  connectWiFi();
}

void loop() {
  unsigned long now = millis();

  if (now - lastSensorTime >= SENSOR_INTERVAL) {
    lastSensorTime = now;

    int lightValue = analogRead(LDR_PIN);

    Serial.print("Light reading: ");
    Serial.println(lightValue);

    saveReading(lightValue);
  }

  if (now - lastRetryTime >= RETRY_INTERVAL) {
    lastRetryTime = now;
    connectWiFi();
    connectMQTT();
  }

  mqtt.loop();
  publishReadings();
}
