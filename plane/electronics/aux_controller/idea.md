# Auxilliary (Avionics) Controller

A logically and electrically separated, non-flight critical module for flight telemetry logging.

It sits inside of the fuselage as an compact single board module inside of the fuselage and persists telemetry to a MicroSD card in flight, or onto WiFi Serial for on ground debugging.

The controller is built on an ESP32, running FreeRTOS-based custom firmware developed with the Arduino Core on on top of ESP-IDF.

The telemetry module sits inside of the fuselage and logs the following data to a MicroSD card for post flight projection and analysis--
1. Flight Speed
1. Current Pitch and Roll
1. Current Altitude
1. Total Flight Time (with automatic takeoff detection and reset on landing)
1. Total Flight Distance
1. Current Location on Maps
1. Current Ambient Temperature

## Sensors

### 1. MPU6050

The MPU6050 module is used
