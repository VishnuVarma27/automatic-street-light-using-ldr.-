
const int LDR_PIN = A0;
const int LED_PIN = LED_BUILTIN;

const unsigned long SENSOR_INTERVAL = 100;
const unsigned long LED_INTERVAL = 1000;

unsigned long previousSensorTime = 0;
unsigned long previousLEDTime = 0;

bool ledState = LOW;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - previousSensorTime >= SENSOR_INTERVAL) {
    previousSensorTime = currentTime;

    int lightValue = analogRead(LDR_PIN);

    Serial.print("Light Value: ");
    Serial.println(lightValue);
  }

  if (currentTime - previousLEDTime >= LED_INTERVAL) {
    previousLEDTime = currentTime;

    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }
}
