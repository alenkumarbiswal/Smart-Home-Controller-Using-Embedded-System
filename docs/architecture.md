# Smart Home Controller - System Architecture

## Overview
The Smart Home Controller is an Arduino UNO based embedded automation system that monitors temperature, humidity, ambient light, and motion. It automatically controls lighting and ventilation and provides a security alarm.

## System Architecture

```text
Sensors
  ├── DHT22
  ├── LDR
  └── PIR
       ↓
  Arduino UNO
       ↓
  Control Logic
   ├── Light Control
   ├── Fan Control
   └── Security Control
       ↓
  Outputs
   ├── Light LED
   ├── Fan LED
   └── Buzzer
       ↓
  User Interface
   ├── 16x2 I2C LCD
   └── Serial Monitor
```

## Data Flow

```text
Read Sensors
     ↓
Handle Buttons
     ↓
Automatic Light Control
     ↓
Automatic Fan Control
     ↓
Security Control
     ↓
Update Outputs
     ↓
Update LCD
     ↓
Serial Diagnostics
     ↓
Repeat
```

## Operating Modes

### Automatic Light
If the environment is dark and motion is detected, the light turns ON.

### Automatic Fan
- Temperature >= 30°C → Fan ON
- Temperature <= 28°C → Fan OFF
- Between 28°C and 30°C → Previous state maintained

### Manual Override
Light and fan buttons allow manual operation.

### Security
When armed, PIR motion detection activates the buzzer.

## Design Principles

- Periodic sensor sampling
- Non-blocking timing using `millis()`
- Software button debouncing
- Fan hysteresis
- State-based control
- Serial diagnostics
