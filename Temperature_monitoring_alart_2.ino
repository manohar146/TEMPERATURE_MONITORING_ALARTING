/*  Water‑Temperature MakaniSul v2
 *  LCD now shows a prompt—“Enter alert temp”—until you supply a value.
 *  After that, it reverts to the live display (Now: xx.x°C).
 */

#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal_I2C.h>

#define ONE_WIRE_BUS 2
#define GREEN_LED    8
#define RED_LED      9
#define BUZZER_PIN  10

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
LiquidCrystal_I2C lcd(0x27, 16, 2);   // adjust 0x27 → 0x3F if needed

float alertTemp = 30.0;   // default threshold
bool  alertSet  = false;  // becomes true after first user entry

// Blink & beep timing
unsigned long tBlink = 0, tBeep = 0, tSerial = 0;
const unsigned long BLINK_INT = 500, BEEP_INT = 1000, SERIAL_INT = 2000;
bool gState = false, buzState = false;

void setup() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED,   OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);
  Serial.println(F("=== Water‑Temperature Monitoring System ==="));
  Serial.println(F("Type your desired alert temperature in °C and press Enter."));
  Serial.print (F("Default is ")); Serial.print(alertTemp,1); Serial.println(F(" °C"));

  lcd.init();
  lcd.backlight();
  showPrompt();                   // first thing user sees

  sensors.begin();
}

void loop() {
  /* ───────────── 1. Check Serial for new threshold ───────────── */
  if (Serial.available()) {
    String in = Serial.readStringUntil('\n');
    in.trim();
    float val = in.toFloat();
    if (val > -55 && val < 125) {
      alertTemp = val;
      alertSet = true;            // we have a confirmed user setting
      Serial.print(F("Alert set to ")); Serial.print(alertTemp,1); Serial.println(F(" °C"));
      flashSetConfirmation();     // one‑second LCD notice
    } else {
      Serial.println(F("Invalid value. Enter –55 … 125."));
    }
  }

  /* ───────────── 2. Read temperature ───────────── */
  sensors.requestTemperatures();
  float T = sensors.getTempCByIndex(0);

  /* ───────────── 3. Update LCD ───────────── */
  if (!alertSet) {
    // keep showing the prompt until first valid entry
    // (screen was already set in showPrompt(), so only refresh every 2 s to avoid flicker)
    static unsigned long tPrompt = 0;
    if (millis() - tPrompt > 2000) { tPrompt = millis(); showPrompt(); }
  } else {
    showLive(T);                  // regular live display
  }

  /* ───────────── 4. Periodic Serial print ───────────── */
  if (millis() - tSerial > SERIAL_INT) {
    tSerial = millis();
    Serial.print(F("Current = ")); Serial.print(T,1);
    Serial.print(F(" °C | Alert @ ")); Serial.println(alertTemp,1);
  }

  /* ───────────── 5. LED & Buzzer behaviour ───────────── */
  if (T < alertTemp) {                           // BELOW threshold
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    if (millis() - tBlink > BLINK_INT) {
      tBlink = millis(); gState = !gState;
      digitalWrite(GREEN_LED, gState);
    }
  } else {                                       // AT / ABOVE threshold
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    if (millis() - tBeep > BEEP_INT) {
      tBeep = millis(); buzState = !buzState;
      digitalWrite(BUZZER_PIN, buzState);
    }
  }
}

/* ── helper: show “Enter alert temp” screen ───────────── */
void showPrompt() {
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Enter alert temp");
  lcd.setCursor(0,1); lcd.print("via Serial");
}

/* ── helper: show live temperature screen ─────────────── */
void showLive(float T) {
  lcd.setCursor(0,0); lcd.print("Now:            ");  // pad to clean old chars
  lcd.setCursor(4,0); lcd.print(T,1);
  lcd.write(223); lcd.print("C");
  lcd.setCursor(0,1); lcd.print("Alert:");
  lcd.print(alertTemp,1); lcd.write(223); lcd.print("C  ");
}

/* ── helper: brief confirmation after setting threshold ─ */
void flashSetConfirmation() {
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Alert set to");
  lcd.setCursor(0,1); lcd.print(alertTemp,1); lcd.write(223); lcd.print("C");
  delay(1000);                // 1‑second pause, then next loop will showLive()
}
