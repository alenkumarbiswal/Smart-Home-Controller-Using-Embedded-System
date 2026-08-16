# Smart Home Controller - Pinout

## Complete Pin Configuration

| Arduino Pin | Device | Function |
|---|---|---|
| A0 | LDR / Potentiometer | Light level |
| D2 | PIR | Motion |
| D3 | DHT22 | Temperature/Humidity |
| D4 | White LED | Light |
| D5 | Blue LED / Fan Driver | Fan |
| D6 | Buzzer | Security alarm |
| D7 | Light Button | Manual light |
| D8 | Fan Button | Manual fan |
| D9 | Security Button | Arm/Disarm |
| A4 | LCD | SDA |
| A5 | LCD | SCL |

## Power

```text
Arduino 5V → DHT22 VCC
Arduino 5V → PIR VCC
Arduino 5V → LCD VCC
```

All appropriate modules share Arduino GND.

## DHT22

```text
VCC  → 5V
DATA → D3
GND  → GND
```

## PIR

```text
VCC → 5V
OUT → D2
GND → GND
```

## LDR

```text
LDR voltage-divider output → A0
```

Wokwi:

```text
Potentiometer SIG → A0
```

## Light LED

```text
D4 → Resistor → LED → GND
```

## Fan

Simulation:

```text
D5 → Blue LED → GND
```

Physical:

```text
D5 → MOSFET/Transistor Driver → DC Fan
```

## Buzzer

```text
D6 → Buzzer positive
Buzzer negative → GND
```

## Buttons

```text
D7 → Light Button → GND
D8 → Fan Button → GND
D9 → Security Button → GND
```

All buttons use:

```cpp
INPUT_PULLUP
```

Therefore:

```text
Released = HIGH
Pressed  = LOW
```

## LCD I2C

```text
LCD VCC → 5V
LCD GND → GND
LCD SDA → A4
LCD SCL → A5
```

LCD address:

```text
0x27
```

## Quick Pin Summary

```text
A0  → LDR
D2  → PIR
D3  → DHT22
D4  → Light
D5  → Fan
D6  → Buzzer
D7  → Light Button
D8  → Fan Button
D9  → Security Button
A4  → LCD SDA
A5  → LCD SCL
```
