
# System Architecture Diagram

```mermaid
flowchart LR
    A[DHT22 Temperature Sensor] --> B[ESP32]
    B --> C[Wi-Fi Network]
    C -->|MQTT TCP Port 1883| D[HiveMQ Public Broker]
    D -->|MQTT over WebSocket Port 8884| E[Web Dashboard]
    E --> F[Current Temperature]
    E --> G[Temperature Status]
    E --> H[Temperature History]

    I[USB Power Supply] --> B
    J[GitHub Pages] --> E
```

## Data Flow

1. The DHT22 sensor measures temperature.
2. The ESP32 reads the sensor data and controls the LED.
3. The ESP32 connects to Wi-Fi and publishes temperature readings using MQTT.
4. HiveMQ receives and distributes the MQTT messages.
5. The web dashboard subscribes to the MQTT topic using WebSockets.
6. The dashboard displays the current temperature, status and reading history.

## Power and Reliability

- The ESP32 is powered through USB during simulation.
- The sensor receives power from the ESP32.
- The firmware uses non-blocking timing with `millis()`.
- MQTT reconnection and temporary offline buffering are implemented.
- The offline buffer is stored in RAM and is lost if the ESP32 resets.

## Security and Limitations

- The project uses a public HiveMQ test broker without authentication.
- No private MQTT credentials or passwords are included in the firmware.
- Public broker messages are not private and should only contain test data.
- A production deployment should use an authenticated broker and encrypted connections.
