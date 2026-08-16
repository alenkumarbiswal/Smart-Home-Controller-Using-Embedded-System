# Smart Home Controller - Troubleshooting Guide

## LCD Blank

Check:

```text
A4 → SDA
A5 → SCL
VCC → 5V
GND → GND
```

Current address:

```text
0x27
```

## Buzzer Does Not Sound

Check:

```text
D6 → Buzzer
Buzzer → GND
```

The firmware must use:

```cpp
tone(BUZZER_PIN, 1000);
```

rather than only:

```cpp
digitalWrite(BUZZER_PIN, HIGH);
```

The buzzer activates only when:

```text
Security = ARMED
+
Motion = DETECTED
```

## PIR Does Not Detect Motion

Check:

```text
VCC → 5V
OUT → D2
GND → GND
```

Serial Monitor should show:

```text
Motion : DETECTED
```

when motion is simulated.

## Light Does Not Turn ON

Automatic light requires:

```text
LDR < 500
+
Motion detected
```

Check the LDR/potentiometer value in Serial Monitor.

Also check:

```text
D4 → Light LED
```

## Fan Does Not Turn ON

Set DHT22 temperature to at least:

```text
30°C
```

Expected:

```text
Fan → ON
```

The fan turns OFF at:

```text
28°C or below
```

## Fan Remains ON at 29°C

This is expected because hysteresis is implemented.

```text
>= 30°C → ON
<= 28°C → OFF
28–30°C → Maintain previous state
```

## Buttons Do Not Work

Check:

```text
D7 → Light Button → GND
D8 → Fan Button → GND
D9 → Security Button → GND
```

Buttons use:

```cpp
INPUT_PULLUP
```

Therefore:

```text
Released = HIGH
Pressed = LOW
```

## DHT22 Invalid Readings

Check:

```text
VCC  → 5V
DATA → D3
GND  → GND
```

Make sure the DHT sensor library is installed.

## Serial Monitor Empty

Use:

```text
9600 baud
```

The firmware contains:

```cpp
Serial.begin(9600);
```

## Wokwi Compilation Error

Check `libraries.txt`:

```text
DHT sensor library
Adafruit Unified Sensor
LiquidCrystal I2C
```

## LED Does Not Turn ON

Check:

- Correct GPIO
- LED polarity
- Ground
- Current-limiting resistor for physical hardware

Light:

```text
D4
```

Fan indicator:

```text
D5
```

## Arduino Resets

Possible causes:

- Excessive current
- Short circuit
- Poor power supply
- Motor connected directly to GPIO

Never drive a motor directly from an Arduino GPIO.

## Physical Fan

Use:

```text
Arduino D5
    ↓
MOSFET / Transistor Driver
    ↓
DC Fan
```

Use an appropriate external motor supply.

## Recommended Debugging Order

```text
1. Check Power
2. Check GND
3. Check Pin Mapping
4. Check Serial Monitor
5. Test Sensors
6. Test Outputs
7. Test Control Logic
8. Test Complete System
```

## Final Verification

```text
[ ] Arduino starts
[ ] LCD works
[ ] DHT22 works
[ ] LDR works
[ ] PIR works
[ ] Automatic light works
[ ] Automatic fan works
[ ] Fan hysteresis works
[ ] Manual light works
[ ] Manual fan works
[ ] Security works
[ ] Buzzer works
[ ] Serial Monitor works
[ ] Wokwi simulation works
[ ] Screenshots captured
[ ] Test results documented
```
