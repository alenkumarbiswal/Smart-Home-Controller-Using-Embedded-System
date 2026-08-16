# Smart Home Controller - Hardware Documentation

## Hardware Overview

The Arduino UNO is the central controller. Sensors provide environmental and motion data, while LEDs, buzzer, LCD, and buttons provide outputs and user interaction.

## Components

| Component | Purpose |
|---|---|
| Arduino UNO | Main controller |
| DHT22 | Temperature and humidity |
| LDR | Ambient light sensing |
| PIR | Motion detection |
| 16x2 I2C LCD | Status display |
| White LED | Light indication |
| Blue LED | Fan indication |
| Buzzer | Security alarm |
| Push buttons | Manual control/security |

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

Physical implementation uses a voltage divider:

```text
5V
 |
LDR
 |
 +---- A0
 |
Resistor
 |
GND
```

In Wokwi, a potentiometer represents the LDR.

## Light

```text
D4 → Current Limiting Resistor → LED → GND
```

## Fan

Simulation:

```text
D5 → Blue LED
```

Physical fan:

```text
D5 → MOSFET/Transistor Driver → DC Fan
```

Never drive a motor directly from an Arduino GPIO.

## Buzzer

```text
D6 → Buzzer → GND
```

The firmware uses `tone()` for alarm generation.

## Buttons

```text
D7 → Light Button → GND
D8 → Fan Button → GND
D9 → Security Button → GND
```

Buttons use `INPUT_PULLUP`.

## LCD

```text
VCC → 5V
GND → GND
SDA → A4
SCL → A5
```

I2C address:

```text
0x27
```

## Safety

Do not connect AC mains or high-current appliances directly to Arduino pins. Use suitable driver circuits, isolation, protection, and appropriately rated components.
