
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// Pin configuration
#define DHT_PIN 15
#define LED_PIN 2
#define DHT_TYPE DHT22

#define TEMP_THRESHOLD 30.0

// WiFi credentials
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// MQTT configuration
const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char* MQTT_TOPIC =
  "upstartinterns/level3/esp32temp-7319/temperature";

// Objects
DHT dht(DHT_PIN, DHT_TYPE);

WiFiClient espClient;
PubSubClient mqtt(espClient);

// Timing intervals
const unsigned long TEMP_INTERVAL = 2000;
const unsigned long HEARTBEAT_INTERVAL = 1000;
const unsigned long WIFI_RETRY_INTERVAL = 5000;
const unsigned long MQTT_RETRY_INTERVAL = 5000;

// Previous execution times
unsigned long lastTempRead = 0;
unsigned long lastHeartbeat = 0;
unsigned long lastWifiAttempt = 0;
unsigned long lastMqttAttempt = 0;

// Offline buffer
struct Reading {
  float temperature;
  unsigned long id;
};

const int BUFFER_SIZE = 20;

Reading bufferData[BUFFER_SIZE];

int head = 0;
int tail = 0;
int bufferCount = 0;

unsigned long readingID = 0;
unsigned long droppedReadings = 0;

// Offline testing
bool forceOffline = false;


// Add reading to buffer
void addToBuffer(float temperature) {

  if (bufferCount >= BUFFER_SIZE) {

    head = (head + 1) % BUFFER_SIZE;
    bufferCount--;

    droppedReadings++;

    Serial.println("Buffer full - oldest reading dropped");
  }

  bufferData[tail].temperature = temperature;
  bufferData[tail].id = ++readingID;

  tail = (tail + 1) % BUFFER_SIZE;
  bufferCount++;

  Serial.print("Reading stored. Buffer size: ");
  Serial.println(bufferCount);
}


// Remove published reading
void removeFromBuffer() {

  head = (head + 1) % BUFFER_SIZE;
  bufferCount--;
}


// Maintain WiFi and MQTT connections
void maintainConnections(unsigned long now) {

  if (forceOffline) {
    return;
  }

  // WiFi reconnection
  if (WiFi.status() != WL_CONNECTED) {

    if (mqtt.connected()) {
      mqtt.disconnect();
    }

    if (now - lastWifiAttempt >= WIFI_RETRY_INTERVAL) {

      lastWifiAttempt = now;

      Serial.println("WiFi disconnected. Reconnecting...");

      WiFi.reconnect();
    }

    return;
  }

  // MQTT reconnection
  if (!mqtt.connected()) {

    if (now - lastMqttAttempt >= MQTT_RETRY_INTERVAL) {

      lastMqttAttempt = now;

      Serial.println("Connecting to MQTT...");

      char clientID[40];

      snprintf(clientID, sizeof(clientID),
        "ESP32Temp-%06X",
        (uint32_t)(ESP.getEfuseMac() & 0xFFFFFF));

      if (mqtt.connect(clientID)) {

        Serial.println("MQTT connected!");

      } else {

        Serial.print("MQTT connection failed. State: ");
        Serial.println(mqtt.state());
      }
    }
  }
}


// Publish buffered readings
void publishBufferedReading() {

  if (!mqtt.connected() || bufferCount == 0) {
    return;
  }

  char payload[100];

  snprintf(payload, sizeof(payload),
    "{\"id\":%lu,\"temperature_c\":%.2f}",
    bufferData[head].id,
    bufferData[head].temperature);

  if (mqtt.publish(MQTT_TOPIC, payload)) {

    Serial.print("MQTT published: ");
    Serial.println(payload);

    removeFromBuffer();

  } else {

    Serial.println("Publish failed. Reading kept in buffer.");
  }
}


// Check serial commands
void checkSerialCommands() {

  if (Serial.available() > 0) {

    char command = Serial.read();

    if (command == 'D' || command == 'd') {

      forceOffline = true;

      mqtt.disconnect();

      WiFi.disconnect();
      WiFi.mode(WIFI_OFF);

      Serial.println("TEST: Network forced OFFLINE");
    }

    if (command == 'R' || command == 'r') {

      forceOffline = false;

      WiFi.mode(WIFI_STA);

      WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

      lastWifiAttempt = millis();

      Serial.println("TEST: Network restored");
    }
  }
}


void setup() {

  Serial.begin(115200);

  dht.begin();

  pinMode(LED_PIN, OUTPUT);

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);

  // WiFi configuration
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  Serial.println("Level 3 IoT Sensor Monitor Started");

  Serial.println("Connecting to WiFi...");

  Serial.println("Type D to disconnect network");

  Serial.println("Type R to reconnect network");
}


void loop() {

  unsigned long currentMillis = millis();

  // Check offline testing commands
  checkSerialCommands();

  // Maintain connections
  maintainConnections(currentMillis);

  // MQTT background processing
  if (mqtt.connected()) {
    mqtt.loop();
  }

  // TASK 1: Temperature reading every 2 seconds
  if (currentMillis - lastTempRead >= TEMP_INTERVAL) {

    lastTempRead = currentMillis;

    float temperature = dht.readTemperature();

    if (isnan(temperature)) {

      Serial.println("Temperature sensor error");

    } else {

      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.println(" C");

      if (temperature > TEMP_THRESHOLD) {

        digitalWrite(LED_PIN, HIGH);

        Serial.println("HIGH TEMPERATURE - LED ON");

      } else {

        digitalWrite(LED_PIN, LOW);

        Serial.println("NORMAL TEMPERATURE - LED OFF");
      }

      // Store every valid reading
      addToBuffer(temperature);
    }
  }

  // TASK 2: Heartbeat every 1 second
  if (currentMillis - lastHeartbeat >= HEARTBEAT_INTERVAL) {

    lastHeartbeat = currentMillis;

    Serial.println("System is running...");
  }

  // TASK 3: Publish stored readings
  publishBufferedReading();
}
