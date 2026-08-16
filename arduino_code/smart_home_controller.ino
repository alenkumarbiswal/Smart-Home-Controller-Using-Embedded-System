#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// =====================================================
// SMART HOME CONTROLLER
// Arduino UNO
// =====================================================

// =====================================================
// PIN CONFIGURATION
// =====================================================

#define LDR_PIN             A0
#define PIR_PIN             2
#define DHT_PIN             3

#define LIGHT_PIN           4
#define FAN_PIN             5
#define BUZZER_PIN          6

#define LIGHT_BUTTON        7
#define FAN_BUTTON          8
#define SECURITY_BUTTON     9

// =====================================================
// SENSOR CONFIGURATION
// =====================================================

#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// =====================================================
// LCD CONFIGURATION
// =====================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);

// =====================================================
// SYSTEM SETTINGS
// =====================================================

// Lower LDR value = darker environment
const int DARK_THRESHOLD = 500;

// Fan hysteresis
const float FAN_ON_TEMP  = 30.0;
const float FAN_OFF_TEMP = 28.0;

// =====================================================
// SYSTEM STATES
// =====================================================

bool lightState = false;
bool fanState = false;

bool securityArmed = false;

bool manualLightMode = false;
bool manualFanMode = false;

// =====================================================
// BUTTON STATES
// =====================================================

bool lastLightButtonState = HIGH;
bool lastFanButtonState = HIGH;
bool lastSecurityButtonState = HIGH;

bool stableLightButtonState = HIGH;
bool stableFanButtonState = HIGH;
bool stableSecurityButtonState = HIGH;

// =====================================================
// TIMERS
// =====================================================

unsigned long lastSensorRead = 0;
unsigned long lastLCDUpdate = 0;
unsigned long lastSerialPrint = 0;

unsigned long lastLightDebounce = 0;
unsigned long lastFanDebounce = 0;
unsigned long lastSecurityDebounce = 0;

unsigned long lastAlarmChange = 0;

// =====================================================
// TIMING SETTINGS
// =====================================================

const unsigned long SENSOR_INTERVAL = 2000;
const unsigned long LCD_INTERVAL = 1000;
const unsigned long SERIAL_INTERVAL = 2000;

const unsigned long DEBOUNCE_DELAY = 50;
const unsigned long ALARM_INTERVAL = 300;

// =====================================================
// SENSOR VALUES
// =====================================================

float temperature = 25.0;
float humidity = 50.0;

int lightLevel = 0;

bool motionDetected = false;

// =====================================================
// ALARM STATE
// =====================================================

bool alarmToneState = false;

// =====================================================
// LCD PAGE
// =====================================================

int lcdPage = 0;

unsigned long lastLCDPageChange = 0;

const unsigned long LCD_PAGE_INTERVAL = 3000;

// =====================================================
// SETUP
// =====================================================

void setup()
{
    Serial.begin(9600);

    // -------------------------------------------------
    // INPUTS
    // -------------------------------------------------

    pinMode(LDR_PIN, INPUT);
    pinMode(PIR_PIN, INPUT);

    // -------------------------------------------------
    // OUTPUTS
    // -------------------------------------------------

    pinMode(LIGHT_PIN, OUTPUT);
    pinMode(FAN_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    // -------------------------------------------------
    // BUTTONS
    // -------------------------------------------------

    pinMode(LIGHT_BUTTON, INPUT_PULLUP);
    pinMode(FAN_BUTTON, INPUT_PULLUP);
    pinMode(SECURITY_BUTTON, INPUT_PULLUP);

    // -------------------------------------------------
    // INITIAL OUTPUT STATE
    // -------------------------------------------------

    digitalWrite(LIGHT_PIN, LOW);
    digitalWrite(FAN_PIN, LOW);

    noTone(BUZZER_PIN);

    // -------------------------------------------------
    // DHT22
    // -------------------------------------------------

    dht.begin();

    // -------------------------------------------------
    // LCD
    // -------------------------------------------------

    lcd.init();
    lcd.backlight();

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("SMART HOME");

    lcd.setCursor(0, 1);
    lcd.print("CONTROLLER");

    delay(2000);

    lcd.clear();

    // -------------------------------------------------
    // SERIAL STARTUP
    // -------------------------------------------------

    Serial.println();
    Serial.println("======================================");
    Serial.println("       SMART HOME CONTROLLER");
    Serial.println("======================================");
    Serial.println("System Status: READY");
    Serial.println();
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop()
{
    readSensors();

    handleButtons();

    automaticLightControl();

    automaticFanControl();

    securityControl();

    updateOutputs();

    updateLCD();

    printSerialData();
}

// =====================================================
// SENSOR READING
// =====================================================

void readSensors()
{
    if (millis() - lastSensorRead >= SENSOR_INTERVAL)
    {
        lastSensorRead = millis();

        // -------------------------------------------------
        // LDR
        // -------------------------------------------------

        lightLevel = analogRead(LDR_PIN);

        // -------------------------------------------------
        // PIR
        // -------------------------------------------------

        motionDetected = digitalRead(PIR_PIN);

        // -------------------------------------------------
        // DHT22
        // -------------------------------------------------

        float newTemperature = dht.readTemperature();
        float newHumidity = dht.readHumidity();

        if (!isnan(newTemperature))
        {
            temperature = newTemperature;
        }

        if (!isnan(newHumidity))
        {
            humidity = newHumidity;
        }
    }
}

// =====================================================
// BUTTON HANDLING
// =====================================================

void handleButtons()
{
    handleLightButton();

    handleFanButton();

    handleSecurityButton();
}

// =====================================================
// LIGHT BUTTON
// =====================================================

void handleLightButton()
{
    bool reading = digitalRead(LIGHT_BUTTON);

    if (reading != lastLightButtonState)
    {
        lastLightDebounce = millis();
    }

    if (millis() - lastLightDebounce > DEBOUNCE_DELAY)
    {
        if (reading != stableLightButtonState)
        {
            stableLightButtonState = reading;

            // Button pressed
            if (stableLightButtonState == LOW)
            {
                manualLightMode = !manualLightMode;

                if (manualLightMode)
                {
                    lightState = !lightState;
                }

                Serial.println("Light button pressed");

                Serial.print("Manual Light Mode: ");
                Serial.println(
                    manualLightMode ? "ON" : "OFF"
                );
            }
        }
    }

    lastLightButtonState = reading;
}

// =====================================================
// FAN BUTTON
// =====================================================

void handleFanButton()
{
    bool reading = digitalRead(FAN_BUTTON);

    if (reading != lastFanButtonState)
    {
        lastFanDebounce = millis();
    }

    if (millis() - lastFanDebounce > DEBOUNCE_DELAY)
    {
        if (reading != stableFanButtonState)
        {
            stableFanButtonState = reading;

            // Button pressed
            if (stableFanButtonState == LOW)
            {
                manualFanMode = !manualFanMode;

                if (manualFanMode)
                {
                    fanState = !fanState;
                }

                Serial.println("Fan button pressed");

                Serial.print("Manual Fan Mode: ");
                Serial.println(
                    manualFanMode ? "ON" : "OFF"
                );
            }
        }
    }

    lastFanButtonState = reading;
}

// =====================================================
// SECURITY BUTTON
// =====================================================

void handleSecurityButton()
{
    bool reading = digitalRead(SECURITY_BUTTON);

    if (reading != lastSecurityButtonState)
    {
        lastSecurityDebounce = millis();
    }

    if (millis() - lastSecurityDebounce > DEBOUNCE_DELAY)
    {
        if (reading != stableSecurityButtonState)
        {
            stableSecurityButtonState = reading;

            // Button pressed
            if (stableSecurityButtonState == LOW)
            {
                securityArmed = !securityArmed;

                Serial.print("Security System: ");

                if (securityArmed)
                {
                    Serial.println("ARMED");
                }
                else
                {
                    Serial.println("DISARMED");
                }
            }
        }
    }

    lastSecurityButtonState = reading;
}

// =====================================================
// AUTOMATIC LIGHT CONTROL
// =====================================================

void automaticLightControl()
{
    // Manual mode has priority
    if (manualLightMode)
    {
        return;
    }

    // Dark + motion = light ON
    if (lightLevel < DARK_THRESHOLD && motionDetected)
    {
        lightState = true;
    }
    else
    {
        lightState = false;
    }
}

// =====================================================
// AUTOMATIC FAN CONTROL
// =====================================================

void automaticFanControl()
{
    // Manual mode has priority
    if (manualFanMode)
    {
        return;
    }

    // -------------------------------------------------
    // FAN HYSTERESIS
    // -------------------------------------------------

    if (temperature >= FAN_ON_TEMP)
    {
        fanState = true;
    }
    else if (temperature <= FAN_OFF_TEMP)
    {
        fanState = false;
    }
}

// =====================================================
// SECURITY CONTROL
// =====================================================

void securityControl()
{
    if (securityArmed && motionDetected)
    {
        // Change alarm tone every 300 ms
        if (millis() - lastAlarmChange >= ALARM_INTERVAL)
        {
            lastAlarmChange = millis();

            alarmToneState = !alarmToneState;

            if (alarmToneState)
            {
                tone(BUZZER_PIN, 1000);
            }
            else
            {
                tone(BUZZER_PIN, 1500);
            }
        }
    }
    else
    {
        noTone(BUZZER_PIN);

        alarmToneState = false;

        lastAlarmChange = millis();
    }
}

// =====================================================
// OUTPUT CONTROL
// =====================================================

void updateOutputs()
{
    // Light
    digitalWrite(
        LIGHT_PIN,
        lightState ? HIGH : LOW
    );

    // Fan
    digitalWrite(
        FAN_PIN,
        fanState ? HIGH : LOW
    );
}

// =====================================================
// LCD UPDATE
// =====================================================

void updateLCD()
{
    if (millis() - lastLCDUpdate < LCD_INTERVAL)
    {
        return;
    }

    lastLCDUpdate = millis();

    // Change page every 3 seconds
    if (millis() - lastLCDPageChange >= LCD_PAGE_INTERVAL)
    {
        lastLCDPageChange = millis();

        lcdPage++;

        if (lcdPage > 2)
        {
            lcdPage = 0;
        }
    }

    lcd.clear();

    // =================================================
    // PAGE 0
    // Temperature + Light
    // =================================================

    if (lcdPage == 0)
    {
        lcd.setCursor(0, 0);

        lcd.print("T:");
        lcd.print(temperature, 1);
        lcd.print("C");

        lcd.setCursor(9, 0);

        lcd.print("H:");
        lcd.print(humidity, 0);
        lcd.print("%");

        lcd.setCursor(0, 1);

        lcd.print("LIGHT:");
        lcd.print(lightState ? "ON " : "OFF");
    }

    // =================================================
    // PAGE 1
    // Fan + Motion
    // =================================================

    else if (lcdPage == 1)
    {
        lcd.setCursor(0, 0);

        lcd.print("FAN:");
        lcd.print(fanState ? "ON " : "OFF");

        lcd.setCursor(9, 0);

        lcd.print("M:");
        lcd.print(motionDetected ? "YES" : "NO");

        lcd.setCursor(0, 1);

        lcd.print("LDR:");
        lcd.print(lightLevel);
    }

    // =================================================
    // PAGE 2
    // Security
    // =================================================

    else if (lcdPage == 2)
    {
        lcd.setCursor(0, 0);

        lcd.print("SECURITY:");

        if (securityArmed)
        {
            lcd.print("ARM");
        }
        else
        {
            lcd.print("OFF");
        }

        lcd.setCursor(0, 1);

        if (securityArmed && motionDetected)
        {
            lcd.print("!! ALERT !!");
        }
        else
        {
            lcd.print("SYSTEM SAFE");
        }
    }
}

// =====================================================
// SERIAL MONITOR
// =====================================================

void printSerialData()
{
    if (millis() - lastSerialPrint < SERIAL_INTERVAL)
    {
        return;
    }

    lastSerialPrint = millis();

    Serial.println();
    Serial.println("--------------------------------------");

    Serial.print("Temperature : ");
    Serial.print(temperature, 1);
    Serial.println(" C");

    Serial.print("Humidity    : ");
    Serial.print(humidity, 1);
    Serial.println(" %");

    Serial.print("LDR Level   : ");
    Serial.println(lightLevel);

    Serial.print("Motion      : ");

    if (motionDetected)
    {
        Serial.println("DETECTED");
    }
    else
    {
        Serial.println("NONE");
    }

    Serial.print("Light       : ");

    if (lightState)
    {
        Serial.println("ON");
    }
    else
    {
        Serial.println("OFF");
    }

    Serial.print("Light Mode  : ");

    if (manualLightMode)
    {
        Serial.println("MANUAL");
    }
    else
    {
        Serial.println("AUTO");
    }

    Serial.print("Fan         : ");

    if (fanState)
    {
        Serial.println("ON");
    }
    else
    {
        Serial.println("OFF");
    }

    Serial.print("Fan Mode    : ");

    if (manualFanMode)
    {
        Serial.println("MANUAL");
    }
    else
    {
        Serial.println("AUTO");
    }

    Serial.print("Security    : ");

    if (securityArmed)
    {
        Serial.println("ARMED");
    }
    else
    {
        Serial.println("DISARMED");
    }

    if (securityArmed && motionDetected)
    {
        Serial.println("!!! SECURITY ALERT !!!");
    }

    Serial.println("--------------------------------------");
}