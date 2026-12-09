
#include <DHTesp.h>

#define DHT_PIN 15
#define LED_PIN 2

#define TEMP_THRESHOLD 30.0

DHTesp dht;

// Task intervals
const unsigned long TEMP_INTERVAL = 2000;
const unsigned long HEARTBEAT_INTERVAL = 1000;

// Previous execution times
unsigned long lastTempRead = 0;
unsigned long lastHeartbeat = 0;

void setup() {
  Serial.begin(115200);

  dht.setup(DHT_PIN, DHTesp::DHT22);

  pinMode(LED_PIN, OUTPUT);

  Serial.println("Non-blocking Sensor Monitor Started");
}

void loop() {

  unsigned long currentMillis = millis();

  // TASK 1: Read temperature every 2 seconds
  if (currentMillis - lastTempRead >= TEMP_INTERVAL) {

    lastTempRead = currentMillis;

    float temperature = dht.getTemperature();

    if (isnan(temperature)) {
      Serial.println("Temperature sensor error");
    }
    else {
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.println(" C");

      if (temperature > TEMP_THRESHOLD) {
        digitalWrite(LED_PIN, HIGH);
        Serial.println("HIGH TEMPERATURE - LED ON");
      }
      else {
        digitalWrite(LED_PIN, LOW);
        Serial.println("NORMAL TEMPERATURE - LED OFF");
      }
    }
  }

  // TASK 2: Print system status every 1 second
  if (currentMillis - lastHeartbeat >= HEARTBEAT_INTERVAL) {

    lastHeartbeat = currentMillis;

    Serial.println("System is running...");
  }
}
