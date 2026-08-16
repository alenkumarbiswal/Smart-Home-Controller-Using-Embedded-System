# Smart Home Controller - Software Documentation

## Software Overview

The firmware is written in Arduino C/C++ and controls sensors, buttons, actuators, LCD, security, and serial diagnostics.

## Main Flow

```text
START
 ↓
Initialize GPIO
 ↓
Initialize DHT22
 ↓
Initialize LCD
 ↓
Read Sensors
 ↓
Handle Buttons
 ↓
Light Control
 ↓
Fan Control
 ↓
Security Control
 ↓
Update Outputs
 ↓
Update LCD
 ↓
Serial Monitoring
 ↓
Repeat
```

## Libraries

```text
Wire
LiquidCrystal_I2C
DHT sensor library
Adafruit Unified Sensor
```

## Sensor Processing

DHT22 values are read periodically. Invalid readings are rejected using `isnan()`.

LDR:

```cpp
lightLevel = analogRead(LDR_PIN);
```

PIR:

```cpp
motionDetected = digitalRead(PIR_PIN);
```

## Light Control

```text
Dark + Motion → Light ON
Otherwise → Light OFF
```

Manual light mode has priority over automatic mode.

## Fan Control

```text
Temperature >= 30°C → ON
Temperature <= 28°C → OFF
28°C < Temperature < 30°C → Maintain state
```

Hysteresis prevents rapid switching.

## Security

```text
Security ARMED + Motion DETECTED
        ↓
Buzzer Alarm
```

The alarm uses alternating tones.

## Button Debouncing

Buttons use `INPUT_PULLUP` and software debouncing to avoid false multiple presses.

## Timing

Normal periodic tasks use `millis()` rather than blocking delays. This allows sensor reading, display updates, serial monitoring, and alarm handling to operate cooperatively.

## LCD

The 16x2 LCD displays:

1. Temperature/humidity and light
2. Fan/motion/LDR
3. Security state

## Serial Monitor

Baud rate:

```text
9600
```

Reported information includes sensor values, output states, operating modes, and security status.

## Future Improvements

- ESP32 migration
- Wi-Fi
- MQTT
- Web dashboard
- Mobile notifications
- EEPROM configuration
- Watchdog timer
- OTA updates
