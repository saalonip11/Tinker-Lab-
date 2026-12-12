
#include <LiquidCrystal.h>

const int TEMP_PIN = A0;
const int LED_GREEN = 2;
const int LED_YELLOW = 3;
const int LED_RED = 4;
const int BTN_RESET = 5;
const int BUZZER = 6;

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const float T_YELLOW = 40.0;
const float T_RED = 50.0;
const float HYST = 2.0;
const unsigned long READ_INTERVAL = 500;

const int SAFE = 0;
const int WARNING = 1;
const int CRITICAL = 2;

int state = SAFE;

float minT = 999.0;
float maxT = -999.0;

unsigned long lastRead = 0;
unsigned long lastBeep = 0;

float readTemperature() {
  long sum = 0;

  for (int i = 0; i < 10; i++) {
    sum += analogRead(TEMP_PIN);
  }

  float voltage = (sum / 10.0) * 5.0 / 1024.0;
  return (voltage - 0.5) * 100.0;
}

int zoneFor(float t) {
  if (t >= T_RED) return CRITICAL;
  if (t >= T_YELLOW) return WARNING;
  return SAFE;
}

void updateState(float t) {
  int target = zoneFor(t);

  if (target > state) {
    state = target;
  }
  else if (target < state) {
    float lowerLimit = (state == CRITICAL) ? T_RED : T_YELLOW;

    if (t < lowerLimit - HYST) {
      state = target;
    }
  }
}

void updateLEDs() {
  digitalWrite(LED_GREEN, state == SAFE);
  digitalWrite(LED_YELLOW, state == WARNING);
  digitalWrite(LED_RED, state == CRITICAL);
}

void updateBuzzer() {
  unsigned long now = millis();

  if (state == WARNING) {
    if (now - lastBeep >= 1000) {
      tone(BUZZER, 1000, 100);
      lastBeep = now;
    }
  }
  else if (state == CRITICAL) {
    if (now - lastBeep >= 300) {
      tone(BUZZER, 2000, 150);
      lastBeep = now;
    }
  }
  else {
    noTone(BUZZER);
  }
}

const char* stateLabel() {
  if (state == SAFE) return "SAFE";
  if (state == WARNING) return "WARN";
  return "CRIT";
}

void updateLCD(float t) {
  char tBuf[8];
  char line[17];

  dtostrf(t, 4, 1, tBuf);

  sprintf(line, "Temp:%s C", tBuf);
  lcd.setCursor(0, 0);
  lcd.print(line);

  sprintf(line, "Status: %s", stateLabel());
  lcd.setCursor(0, 1);
  lcd.print(line);
}

void setup() {
  Serial.begin(9600);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(BTN_RESET, INPUT_PULLUP);

  lcd.begin(16, 2);
  lcd.print("Temp Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Alert System");

  delay(1500);
  lcd.clear();
}

void loop() {
  if (digitalRead(BTN_RESET) == LOW) {
    minT = 999.0;
    maxT = -999.0;
  }

  unsigned long now = millis();

  if (now - lastRead >= READ_INTERVAL) {
    lastRead = now;

    float t = readTemperature();

    if (t < minT) minT = t;
    if (t > maxT) maxT = t;

    updateState(t);
    updateLEDs();
    updateLCD(t);

    Serial.print(t, 1);
    Serial.print(" C | State: ");
    Serial.print(stateLabel());
    Serial.print(" | Min: ");
    Serial.print(minT, 1);
    Serial.print(" | Max: ");
    Serial.println(maxT, 1);
  }

  updateBuzzer();
}
