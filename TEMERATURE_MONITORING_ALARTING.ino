/*  Water‑Temperature MakaniSul
 *  – Green LED blinks while temp < alert set‑point
 *  – Red LED + buzzer beep when threshold reached/exceeded
 *  – User sets alert temperature via Serial Monitor
 *  – LCD shows title and live temperature
 */

#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal_I2C.h>

#define ONE_WIRE_BUS 2
#define GREEN_LED    8
#define RED_LED      9
#define BUZZER_PIN  10

// objects
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
LiquidCrystal_I2C lcd(0x27, 16, 2);   // adjust 0x27 if your backpack uses 0x3F

// user‑set alert temperature (°C)
float alertTemp = 20.0;

// timing for LED blink & buzzer beep
unsigned long previousMillisBlink = 0;
const unsigned long blinkInterval = 500;   // 0.5 s
bool greenState = false;

unsigned long previousMillisBeep = 0;
const unsigned long beepInterval = 1000;   // 1 s
bool beepState = false;

void setup() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED,   OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);
  Serial.println(F("=== Water‑Temperature Monitoring System ==="));
  Serial.println(F("Type your desired alert temperature in °C and press Enter."));
  Serial.print(F("Default is "));
  Serial.print(alertTemp, 1);
  Serial.println(F(" °C"));

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp Monitor Sys");
  lcd.setCursor(0, 1);
  lcd.print("Set alert via PC");

  sensors.begin();
}

void loop() {
  // 1. Handle new Serial input for threshold --------------------------
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    float newTemp = input.toFloat();
    if (newTemp > -55 && newTemp < 125) {          // DS18B20 range
      alertTemp = newTemp;
      Serial.print(F("Alert temperature set to "));
      Serial.print(alertTemp, 1);
      Serial.println(F(" °C"));
    } else {
      Serial.println(F("Invalid value. Enter a number between -55 and 125."));
    }
  }

  // 2. Read temperature ----------------------------------------------
  sensors.requestTemperatures();
  float currentTemp = sensors.getTempCByIndex(0);

  // 3. Update LCD -----------------------------------------------------
  lcd.setCursor(0, 0);
  lcd.print("Temp Monitor Sys ");
  lcd.setCursor(0, 1);
  lcd.print("Now:");
  lcd.print(currentTemp, 1);
  lcd.print((char)223);  // degree symbol
  lcd.print("C ");

  // 4. Serial output --------------------------------------------------
  static unsigned long previousPrint = 0;
  if (millis() - previousPrint > 2000) {  // update every 2 s
    previousPrint = millis();
    Serial.print(F("Current Temp = "));
    Serial.print(currentTemp, 1);
    Serial.print(F(" °C  | Alert @ "));
    Serial.print(alertTemp, 1);
    Serial.println(F(" °C"));
  }

  // 5. Logic: below threshold ----------------------------------------
  if (currentTemp < alertTemp) {
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    // Green LED blink (non‑blocking)
    if (millis() - previousMillisBlink >= blinkInterval) {
      previousMillisBlink = millis();
      greenState = !greenState;
      digitalWrite(GREEN_LED, greenState);
    }
  }
  // 6. Logic: threshold reached/exceeded ------------------------------
  else {
    digitalWrite(GREEN_LED, LOW);  // stop blinking
    digitalWrite(RED_LED, HIGH);

    // Buzzer beep pattern (1 s on / 1 s off)
    if (millis() - previousMillisBeep >= beepInterval) {
      previousMillisBeep = millis();
      beepState = !beepState;
      digitalWrite(BUZZER_PIN, beepState);
    }
  }
}
