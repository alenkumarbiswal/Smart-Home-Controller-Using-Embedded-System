# Smart Home Controller — Embedded Systems Project

> **An Arduino UNO based smart home automation and security system with automatic lighting, temperature-based fan control, motion detection, manual override, security alarm, and LCD monitoring.**

---

## 📌 Project Overview

The **Smart Home Controller** is an embedded automation project developed using an **Arduino UNO**.

The system continuously monitors:

* 🌡️ Temperature
* 💧 Humidity
* 💡 Ambient light
* 🚶 Motion

Based on these inputs, it automatically controls:

* 💡 Room light
* 🌀 Fan
* 🔔 Security buzzer

The system also provides **manual override controls**, an **I2C LCD display**, and **Serial Monitor diagnostics**.

The complete project can be tested using **Wokwi simulation**, making it possible to demonstrate the project even without physical hardware.

---

# 🎯 Objectives

The main objectives of this project are:

1. Implement sensor interfacing using Arduino.
2. Automatically control lights using ambient light and motion.
3. Automatically control a fan based on temperature.
4. Implement temperature hysteresis to prevent rapid switching.
5. Provide manual control of appliances.
6. Implement a basic security alarm system.
7. Display system status on an LCD.
8. Provide serial debugging information.
9. Create a virtual hardware simulation.
10. Document the project using an industry-style GitHub structure.

---

# ⚙️ Features

| Feature                    | Description                                           |
| -------------------------- | ----------------------------------------------------- |
| 🌡️ Temperature Monitoring | DHT22 measures temperature                            |
| 💧 Humidity Monitoring     | DHT22 measures humidity                               |
| 💡 Automatic Lighting      | Light turns ON when it is dark and motion is detected |
| 🌀 Automatic Fan           | Fan activates at high temperature                     |
| 🚶 Motion Detection        | PIR detects movement                                  |
| 🔘 Manual Override         | Buttons manually control light and fan                |
| 🔐 Security Mode           | Security can be armed/disarmed                        |
| 🚨 Security Alarm          | Buzzer activates when motion is detected while armed  |
| 📟 LCD Display             | Displays system status                                |
| 🖥️ Serial Monitor         | Provides debugging information                        |
| 🧪 Virtual Simulation      | Complete Wokwi simulation                             |
| 🔄 Fan Hysteresis          | Prevents rapid fan switching                          |

---

# 🧠 System Architecture

```text
                    ┌─────────────────────┐
                    │       SENSORS       │
                    ├─────────────────────┤
                    │ DHT22               │
                    │ Temperature/Humidity│
                    │                     │
                    │ LDR                 │
                    │ Light Level         │
                    │                     │
                    │ PIR                 │
                    │ Motion              │
                    └──────────┬──────────┘
                               │
                               ▼
                    ┌─────────────────────┐
                    │     ARDUINO UNO      │
                    │                     │
                    │ Sensor Processing   │
                    │ Control Logic       │
                    │ State Management    │
                    │ Security Logic      │
                    └──────────┬──────────┘
                               │
              ┌────────────────┼────────────────┐
              │                │                │
              ▼                ▼                ▼
        ┌──────────┐      ┌──────────┐    ┌──────────┐
        │  LIGHT   │      │   FAN    │    │  BUZZER  │
        │   LED    │      │   LED    │    │  ALARM   │
        └──────────┘      └──────────┘    └──────────┘
                              
                    ┌─────────────────────┐
                    │    USER INTERFACE   │
                    ├─────────────────────┤
                    │ I2C LCD             │
                    │ Push Buttons        │
                    │ Serial Monitor      │
                    └─────────────────────┘
```

---

# 🔌 Components

| Component         |    Quantity | Purpose                  |
| ----------------- | ----------: | ------------------------ |
| Arduino UNO       |           1 | Main microcontroller     |
| DHT22             |           1 | Temperature & humidity   |
| PIR Motion Sensor |           1 | Motion detection         |
| LDR               |           1 | Light sensing            |
| Potentiometer     |           1 | LDR replacement in Wokwi |
| 16x2 I2C LCD      |           1 | Status display           |
| White LED         |           1 | Light simulation         |
| Blue LED          |           1 | Fan simulation           |
| Buzzer            |           1 | Security alarm           |
| Push Button       |           3 | Manual/security control  |
| Resistors         | As required | LED/LDR circuits         |
| Breadboard        |           1 | Physical prototype       |

---

# 📍 Pin Configuration

| Arduino Pin | Component       | Function             |
| ----------- | --------------- | -------------------- |
| A0          | LDR             | Light level          |
| D2          | PIR             | Motion detection     |
| D3          | DHT22           | Temperature/Humidity |
| D4          | White LED       | Light                |
| D5          | Blue LED        | Fan                  |
| D6          | Buzzer          | Security alarm       |
| D7          | Light Button    | Manual light         |
| D8          | Fan Button      | Manual fan           |
| D9          | Security Button | Security mode        |
| A4          | LCD             | SDA                  |
| A5          | LCD             | SCL                  |

### LCD

```text
LCD VCC → Arduino 5V
LCD GND → Arduino GND
LCD SDA → Arduino A4
LCD SCL → Arduino A5
```

LCD address:

```text
0x27
```

---

# 💡 Automatic Light Control

The light uses both the **LDR** and **PIR**.

Configured threshold:

```cpp
const int DARK_THRESHOLD = 500;
```

Logic:

```text
             Is it dark?
              /       \
            NO         YES
            │           │
       Light OFF    Motion?
                     /    \
                   NO      YES
                   │         │
              Light OFF   Light ON
```

### Condition

```text
LDR < 500
AND
Motion detected
```

→ **Light ON**

Otherwise → **Light OFF**

---

# 🌀 Automatic Fan Control

The fan is controlled using temperature hysteresis.

```text
Fan ON  = 30°C
Fan OFF = 28°C
```

### Logic

```text
Temperature >= 30°C
        ↓
      FAN ON

Temperature <= 28°C
        ↓
      FAN OFF

28°C < Temperature < 30°C
        ↓
   Keep Previous State
```

### Why hysteresis?

Without hysteresis, the fan could repeatedly switch:

```text
ON → OFF → ON → OFF
```

when the temperature is close to the threshold.

Hysteresis improves stability and reduces unnecessary switching.

---

# 🚶 Motion Detection

The PIR sensor provides a digital signal.

```text
LOW  → No motion
HIGH → Motion detected
```

The Arduino reads:

```cpp
motionDetected = digitalRead(PIR_PIN);
```

Motion is used for:

* Automatic lighting
* Security alarm

---

# 🔘 Manual Override

The system provides two manual control buttons.

### Light Button

```text
D7 → Light Button → GND
```

### Fan Button

```text
D8 → Fan Button → GND
```

Buttons use:

```cpp
INPUT_PULLUP
```

Therefore:

```text
Released → HIGH
Pressed  → LOW
```

Manual mode has priority over automatic control.

---

# 🔐 Security System

The third button controls the security mode.

```text
D9 → Security Button → GND
```

### Security workflow

```text
DISARMED
    ↓
Security Button
    ↓
ARMED
    ↓
Motion Detected
    ↓
SECURITY ALERT
    ↓
BUZZER ON
```

The buzzer generates an audible alarm using `tone()`.

Example:

```cpp
tone(BUZZER_PIN, 1000);
```

and:

```cpp
tone(BUZZER_PIN, 1500);
```

---

# 📟 LCD Display

The project uses a **16x2 I2C LCD**.

Example information displayed:

```text
T:30.5C L:ON
F:ON S:ARM
```

During a security event:

```text
SECURITY ALERT
```

The display provides quick information about the current system state.

---

# 🖥️ Serial Monitor

Serial communication operates at:

```text
9600 baud
```

The Serial Monitor reports:

```text
Temperature
Humidity
Light Level
Motion
Light State
Fan State
Security State
```

Example:

```text
--------------------------------
Temperature: 30.50 C
Humidity: 56.50 %
Light Level: 400
Motion: DETECTED
Light: ON
Fan: ON
Security: ARMED
--------------------------------
```

---

# 🧑‍💻 Software Structure

Main firmware:

```text
arduino_code/
└── smart_home_controller.ino
```

Major functions:

```cpp
setup()
loop()

readSensors()
handleButtons()
automaticLightControl()
automaticFanControl()
securityControl()
updateOutputs()
updateLCD()
printSerialData()
```

This modular structure makes the firmware easier to understand, debug, and extend.

---

# ⏱️ Timing Strategy

The project uses:

```cpp
millis()
```

for periodic tasks.

This allows the controller to perform multiple operations without continuously blocking the processor.

Major timing intervals include:

```text
Sensor reading       → 2 seconds
LCD update            → 1 second
Serial output         → 2 seconds
Main loop             → short cooperative delay
```

---

# 🧪 Virtual Simulation

The project supports **Wokwi simulation**.

Simulation components include:

```text
Arduino UNO
DHT22
PIR Motion Sensor
Potentiometer
White LED
Blue LED
Buzzer
3 Push Buttons
16x2 I2C LCD
```

The potentiometer is used as a virtual replacement for the LDR.

---

# ▶️ Running the Wokwi Simulation

1. Open the project in Wokwi.
2. Load the Arduino UNO circuit.
3. Load the firmware.
4. Install the required libraries.
5. Start simulation.
6. Open Serial Monitor.
7. Change the DHT22 temperature.
8. Adjust the potentiometer.
9. Trigger the PIR sensor.
10. Test the buttons.
11. Arm security.
12. Trigger motion.
13. Verify the buzzer.

---

# 📚 Required Libraries

Install:

```text
DHT sensor library
Adafruit Unified Sensor
LiquidCrystal I2C
```

Built-in:

```text
Wire
```

---

# 📁 Project Structure

```text
Smart-Home-Controller-Embedded-System/
│
├── arduino_code/
│   └── smart_home_controller.ino
│
├── simulation/
│   ├── diagram.json
│   └── libraries.txt
│
├── circuit_diagram/
│
├── test_cases/
│
├── outputs/
│
├── screenshots/
│
├── reports/
│
├── docs/
│   ├── architecture.md
│   ├── hardware.md
│   ├── software.md
│   ├── pinout.md
│   ├── control_logic.md
│   └── troubleshooting.md
│
├── README.md
└── .gitignore
```

---

# 📖 Documentation

Detailed documentation is available in:

| Document             | Description                        |
| -------------------- | ---------------------------------- |
| `architecture.md`    | System architecture                |
| `hardware.md`        | Hardware and component information |
| `software.md`        | Firmware architecture              |
| `pinout.md`          | Complete Arduino pin mapping       |
| `control_logic.md`   | Automation and security logic      |
| `troubleshooting.md` | Debugging guide                    |

---

# 🧪 Testing Strategy

## Test Case 1 — DHT22

**Input:** Change temperature.

**Expected:**

```text
LCD temperature updates
Serial temperature updates
```

---

## Test Case 2 — Automatic Fan

**Input:**

```text
Temperature = 31°C
```

**Expected:**

```text
Fan = ON
```

---

## Test Case 3 — Fan Hysteresis

**Input:**

```text
Temperature = 29°C
```

**Expected:**

```text
Fan maintains previous state
```

---

## Test Case 4 — Automatic Light

**Input:**

```text
LDR < 500
Motion = detected
```

**Expected:**

```text
Light = ON
```

---

## Test Case 5 — No Motion

**Input:**

```text
Dark environment
No motion
```

**Expected:**

```text
Light = OFF
```

---

## Test Case 6 — Manual Light

**Action:**

Press light button.

**Expected:**

```text
Manual Light Mode
Light state toggles
```

---

## Test Case 7 — Manual Fan

**Action:**

Press fan button.

**Expected:**

```text
Manual Fan Mode
Fan state toggles
```

---

## Test Case 8 — Security

**Action:**

```text
Arm security
Trigger PIR
```

**Expected:**

```text
Security Alert
Buzzer ON
```

---

# 📸 Proof-of-Work Screenshots

Recommended screenshots for GitHub:

```text
screenshots/
├── wokwi_full_circuit.png
├── lcd_startup.png
├── temperature_fan.png
├── automatic_light.png
├── manual_override.png
├── security_armed.png
├── security_alert.png
├── serial_monitor.png
└── final_simulation.png
```

These screenshots provide evidence that the project was actually implemented and tested.

---

# 📊 Expected Results

| Function       | Expected Result                |
| -------------- | ------------------------------ |
| DHT22          | Temperature/Humidity displayed |
| LDR            | Light level detected           |
| PIR            | Motion detected                |
| Auto Light     | Dark + motion → ON             |
| Auto Fan       | >=30°C → ON                    |
| Fan Hysteresis | Stable 28–30°C operation       |
| Manual Light   | Button toggles control         |
| Manual Fan     | Button toggles control         |
| Security       | Armed/disarmed                 |
| Buzzer         | Motion while armed → ON        |
| LCD            | Status displayed               |
| Serial         | Diagnostic data displayed      |

---

# 🔧 Physical Hardware Implementation

For a real prototype, LEDs can represent appliances during demonstration.

For actual appliances:

```text
Arduino
   ↓
Driver Circuit
   ↓
Relay / MOSFET
   ↓
Appliance
```

For a DC fan:

```text
Arduino GPIO
     ↓
MOSFET Driver
     ↓
External Power Supply
     ↓
DC Fan
```

**Do not connect AC mains directly to Arduino GPIO pins.**

Use appropriately rated switching, isolation, fusing, enclosure, and protection according to the appliance and electrical regulations.

---

# 🚀 Future Improvements

The project can be upgraded from a local Arduino controller into an IoT smart-home platform.

### ESP32 Upgrade

```text
Arduino UNO
     ↓
ESP32
     ↓
Wi-Fi
     ↓
MQTT / Web Server
     ↓
Mobile / Web Dashboard
```

Possible features:

* 📱 Mobile control
* 🌐 Web dashboard
* ☁️ Cloud monitoring
* 🔔 Remote notifications
* 📊 Energy monitoring
* 🏠 Multiple-room control
* 🔐 User authentication
* 📡 MQTT communication
* 🔄 OTA firmware updates
* 💾 EEPROM configuration
* ⏰ Scheduled automation

---

# 🎓 Skills Demonstrated

This project demonstrates practical knowledge of:

* Embedded C/C++
* Arduino programming
* Microcontroller GPIO
* Digital input/output
* Analog input
* Sensor interfacing
* DHT22 communication
* PIR motion detection
* LDR interfacing
* I2C communication
* LCD interfacing
* PWM/tone-based buzzer control
* Button debouncing
* State management
* Hysteresis control
* Embedded debugging
* Virtual hardware simulation
* Git/GitHub
* Technical documentation

---

# 💼 Interview Talking Points

### Why did you use hysteresis for the fan?

> Hysteresis prevents rapid ON/OFF switching when the temperature fluctuates around the threshold. I used 30°C as the ON threshold and 28°C as the OFF threshold.

### Why use `millis()`?

> `millis()` allows periodic tasks to execute without blocking the main control loop, making the firmware more responsive.

### Why use `INPUT_PULLUP`?

> It reduces the need for an external pull-up resistor and provides a stable default HIGH input state. Pressing the button connects the pin to ground and produces LOW.

### Why can't a fan be connected directly to Arduino?

> Arduino GPIO pins cannot safely supply the current required by a motor. A transistor or MOSFET driver with an appropriate external supply is required.

### How does the security system work?

> When security is armed, the controller monitors the PIR sensor. If motion is detected, it activates the buzzer and displays a security alert.

### Why use Wokwi?

> Wokwi allows the embedded firmware and circuit logic to be tested virtually when physical hardware is unavailable.

---

# 👨‍💻 Author

**Alen Kumar Biswal**

B.Tech Computer Science & Engineering Student
---

# ⭐ Project Summary

```text
Smart Home Controller
        │
        ├── DHT22
        │    ├── Temperature
        │    └── Humidity
        │
        ├── LDR
        │    └── Automatic Light
        │
        ├── PIR
        │    ├── Light Automation
        │    └── Security
        │
        ├── Fan
        │    └── Temperature Control
        │
        ├── Buzzer
        │    └── Security Alarm
        │
        ├── LCD
        │    └── System Status
        │
        └── Buttons
             ├── Light Override
             ├── Fan Override
             └── Security
```

**A complete embedded-system proof-of-work project combining sensor interfacing, automation, security, user interaction, simulation, testing, and GitHub-ready documentation.**
# Smart-Home-Controller-Using-Embedded-System
#   S m a r t - H o m e - C o n t r o l l e r - U s i n g - E m b e d d e d - S y s t e m  
 