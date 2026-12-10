# ESP32 Temperature Monitoring System – Level 3

## Project Overview
An ESP32-based temperature monitoring system using a DHT22 sensor. It reads temperature values, controls an LED, and sends readings to an MQTT broker using WiFi.

## Features
- Reads temperature every 2 seconds.
- Turns the LED ON when temperature exceeds 30°C.
- Publishes temperature readings to HiveMQ using MQTT.
- Detects network disconnection and attempts reconnection.
- Stores readings in an offline buffer when disconnected.
- Sends buffered readings after reconnection.
- Uses non-blocking timing with `millis()`.

## Components
- ESP32
- DHT22 temperature sensor
- LED
- 220-ohm resistor
- Wokwi simulator

## Connections

| Component | ESP32 pin |
|---|---|
| DHT22 VCC | 3V3 |
| DHT22 DATA | GPIO 15 |
| DHT22 GND | GND |
| LED anode (through resistor) | GPIO 2 |
| LED cathode | GND |

## MQTT Configuration
- Broker: broker.hivemq.com
- Port: 1883
- Topic: `upstartinterns/level3/esp32temp-7319/temperature`
- Data format: JSON

Example:
`{"id":1,"temperature_c":24.50}`

## Offline Buffering
When the network is disconnected, temperature readings are stored in a RAM buffer. After reconnection, the ESP32 publishes the stored readings to HiveMQ.

The buffer holds up to 20 readings. If full, the oldest reading is dropped. Buffered readings are lost if the ESP32 resets or loses power.

## Testing
- Verified temperature readings in Wokwi.
- Verified MQTT messages arriving in HiveMQ.
- Tested network disconnection using the `D` command.
- Tested network restoration using the `R` command.
- Verified delivery of buffered readings after reconnection.

## Serial Commands
- `D` – Force network offline for testing.
- `R` – Restore network connection.

## Libraries
- DHT sensor library for ESPx
- PubSubClient

## Limitations
- Offline buffer uses RAM and is not persistent.
- MQTT publishing uses QoS 0.

## Simulator
Built and tested using Wokwi.
