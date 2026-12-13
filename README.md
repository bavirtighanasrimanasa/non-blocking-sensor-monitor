
# ESP32 IoT Temperature Monitoring System

## Level 4 Capstone Project – UpStartInterns Embedded Systems & IoT Internship

## 1. Project Overview

This project is an IoT-based real-time temperature monitoring system using an ESP32, DHT22 temperature sensor, MQTT communication and a web dashboard.

The system collects temperature readings, publishes them to an MQTT broker and displays live readings on a browser dashboard.

An LED indicates high temperature conditions.

## 2. System Architecture

DHT22 Sensor → ESP32 → Wi-Fi → HiveMQ MQTT Broker → Web Dashboard

See [System Architecture Diagram](system-diagram.md).

## 3. Hardware and Software Requirements

### Hardware
- ESP32 development board
- DHT22 temperature sensor
- LED
- 220-ohm resistor
- USB power supply

### Software and Services
- Wokwi ESP32 simulator
- Arduino IDE-compatible firmware
- HiveMQ public MQTT broker
- MQTT.js JavaScript library
- GitHub Pages

## 4. Pin Connections

| Component | ESP32 Connection |
|---|---|
| DHT22 VCC | 3.3V |
| DHT22 DATA | GPIO 15 |
| DHT22 GND | GND |
| LED anode (through 220Ω resistor) | GPIO 2 |
| LED cathode | GND |

## 5. MQTT Configuration

- Broker: broker.hivemq.com
- ESP32 MQTT port: 1883
- Dashboard WebSocket port: 8884
- Topic: upstartinterns/level3/esp32temp-7319/temperature

Example JSON message:

```json
{
  "id": 1,
  "temperature_c": 35.20
}
```

## 6. Dashboard Features

- Real-time temperature display
- MQTT connection status
- Normal and high-temperature indication
- Latest reading timestamp
- Temperature history
- MQTT reconnection button

Dashboard: https://bavirtighanasrimanasa.github.io/non-blocking-sensor-monitor/dashboard.html

## 7. Temperature Threshold

- Temperature above 30°C: HIGH TEMPERATURE and LED ON.
- Temperature at or below 30°C: NORMAL TEMPERATURE and LED OFF.

## 8. Reliability

- Non-blocking timing using millis().
- MQTT reconnection handling.
- Temporary offline message buffering in RAM.
- Oldest buffered readings are discarded when the buffer is full.
- Buffered readings are not retained after a device reset or power loss.

## 9. Power Considerations

- The ESP32 is powered through USB in the simulation.
- The DHT22 receives power from the ESP32 3.3V pin.
- A practical hardware deployment requires a stable regulated power supply.
- Battery runtime has not been measured or validated.

## 10. Security Considerations

- The project uses the public HiveMQ test broker without authentication.
- No private broker credentials are included in the firmware.
- Public broker messages are not private.
- A production system should use an authenticated MQTT broker, encrypted communication and secure credential storage.

## 11. Testing and Validation

The following tests were performed:

| Test | Result |
|---|---|
| Normal temperature reading | Passed |
| High temperature reading | Passed |
| LED response | Passed |
| MQTT connection | Passed |
| MQTT message publishing | Passed |
| Dashboard live updates | Passed |
| Temperature history | Passed |

Example test readings:
- 19.30°C – NORMAL TEMPERATURE
- 27.80°C – NORMAL TEMPERATURE
- 35.20°C – HIGH TEMPERATURE

## 12. How to Run

1. Open the Wokwi ESP32 project.
2. Start the simulation.
3. Open the Serial Monitor.
4. Verify Wi-Fi and MQTT connections.
5. Open the dashboard link in a browser.
6. Change the DHT22 temperature value in Wokwi.
7. Observe the updated temperature and status on the dashboard.

## 13. Project Limitations

- Uses a public MQTT test broker.
- Offline messages are stored temporarily in RAM.
- Battery operation has not been tested.
- The project is demonstrated using simulation.

## 14. Author

UpStartInterns Embedded Systems & IoT Internship – Level 4 Capstone
