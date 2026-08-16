# Smart Home Controller - Control Logic

## Overview

The controller converts sensor readings and button inputs into actuator states.

## Light Logic

```text
             Start
               ↓
       Manual Light Mode?
        /             \
      YES              NO
       ↓                ↓
 Keep Manual        LDR < 500?
                     /       \
                   NO         YES
                   ↓           ↓
               Light OFF    Motion?
                             /    \
                           NO      YES
                           ↓         ↓
                       Light OFF  Light ON
```

## Fan Logic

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

## Hysteresis

Hysteresis prevents rapid ON/OFF switching when temperature is close to the threshold.

Without hysteresis:

```text
29.9 → OFF
30.1 → ON
29.9 → OFF
30.1 → ON
```

With hysteresis:

```text
>= 30°C → ON
<= 28°C → OFF
28–30°C → Maintain state
```

## Manual Light

```text
AUTO
 ↓
Light Button
 ↓
MANUAL
 ↓
Toggle Light
```

Another button press returns to automatic operation.

## Manual Fan

```text
AUTO
 ↓
Fan Button
 ↓
MANUAL
 ↓
Toggle Fan
```

Another button press returns to automatic operation.

## Security

```text
DISARMED
   ↓
Security Button
   ↓
ARMED
```

When armed:

```text
Motion Detected
      ↓
Security Alert
      ↓
Buzzer
```

## Alarm

The buzzer alternates:

```text
1000 Hz
 ↓
1500 Hz
 ↓
1000 Hz
 ↓
1500 Hz
```

## Priority

```text
Manual Mode > Automatic Mode
```

Security alarm is independently controlled by security state and motion.

## Main Sequence

```text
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
LCD
 ↓
Serial
 ↓
Repeat
```

## Fault Handling

Invalid DHT22 readings are ignored so that the last valid sensor values remain available.
