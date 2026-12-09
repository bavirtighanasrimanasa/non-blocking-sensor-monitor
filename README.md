# Non-Blocking ESP32 Sensor Monitor

## Project Description
This project uses an ESP32 and DHT22 temperature sensor to monitor temperature and control an LED.

## Components
- ESP32 DevKit V1
- DHT22 Temperature Sensor
- LED

## Features
- Reads temperature every 2 seconds.
- Turns the LED ON when temperature exceeds 30°C.
- Turns the LED OFF when temperature is 30°C or below.
- Prints system status every 1 second.
- Uses millis() for non-blocking timing.
- No delay() function in the main loop.

## Why Non-Blocking Timing?
The previous program used delay(2000), which stopped the main loop for 2 seconds.

The updated program uses millis() to check elapsed time. This allows multiple tasks to execute at different intervals without deliberately pausing the main loop.

Two independent tasks are implemented:
1. Temperature monitoring – every 2 seconds.
2. System status printing – every 1 second.

## How to Run
1. Open the project in Wokwi.
2. Start the ESP32 simulation.
3. Open the Serial Monitor.
4. Change the temperature to test the LED response.

## Result
The ESP32 monitors temperature and controls the LED while independently printing system status at a different rate.
