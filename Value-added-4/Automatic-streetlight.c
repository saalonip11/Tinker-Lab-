
const int LDR_PIN = A0;

const int LED_PINS[] = {2, 6, 8, 10, 11, 12, 13};

const int LED_COUNT = 7;
const int DUSK_LEDS = 3;

const unsigned long CAL_TIME = 5000;
const unsigned long CONFIRM_TIME = 1500;
const unsigned long PRINT_INTERVAL = 500;

const int DAY = 0;
const int DUSK = 1;
const int NIGHT = 2;

int state = DAY;
int pending = DAY;

unsigned long pendingSince = 0;
unsigned long lastPrint = 0;

int darkEnter, darkExit, duskEnter, duskExit;

int readLDR() {
  long sum = 0;

  for (int i = 0; i < 5; i++) {
    sum += analogRead(LDR_PIN);
  }

  return sum / 5;
}

void computeThresholds(int lo, int hi) {
  long range = hi - lo;

  darkEnter = lo + (range * 25) / 100;
  darkExit = lo + (range * 35) / 100;

  duskEnter = lo + (range * 60) / 100;
  duskExit = lo + (range * 70) / 100;
}

void showLeds(int count) {
  for (int i = 0; i < LED_COUNT; i++) {
    digitalWrite(LED_PINS[i], i < count ? HIGH : LOW);
  }

  delay(60);
}

int ledsFor(int s) {
  if (s == NIGHT) return LED_COUNT;
  if (s == DUSK) return DUSK_LEDS;
  return 0;
}

const char* stateName(int s) {
  if (s == NIGHT) return "NIGHT";
  if (s == DUSK) return "DUSK";
  return "DAY";
}

void calibrate() {
  Serial.println("Calibration: change light from bright to dark");

  int lo = 1023;
  int hi = 0;

  unsigned long start = millis();

  while (millis() - start < CAL_TIME) {
    int v = readLDR();

    if (v < lo) lo = v;
    if (v > hi) hi = v;

    delay(20);
  }

  if (hi - lo < 100) {
    Serial.println("Range too small, using default values");
    lo = 0;
    hi = 800;
  }

  computeThresholds(lo, hi);

  Serial.print("Min: ");
  Serial.println(lo);

  Serial.print("Max: ");
  Serial.println(hi);

  Serial.print("Dark below: ");
  Serial.println(darkEnter);

  Serial.print("Dusk below: ");
  Serial.println(duskEnter);

  Serial.println("Calibration done");

  state = DAY;
  pending = DAY;
  showLeds(0);
}

int targetFor(int v) {
  if (state == NIGHT) {
    if (v > duskExit) return DUSK;
    return NIGHT;
  }

  if (state == DUSK) {
    if (v > duskExit) return NIGHT;
    if (v < duskEnter) return DAY;
    return DUSK;
  }

  if (v < darkEnter) return NIGHT;
  if (v < duskEnter) return DUSK;

  return DAY;
}

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }

  calibrate();
}

void loop() {
  int v = readLDR();
  int target = targetFor(v);

  if (target != state) {
    if (target != pending) {
      pending = target;
      pendingSince = millis();
    }
    else if (millis() - pendingSince >= CONFIRM_TIME) {
      state = target;
      showLeds(ledsFor(state));
    }
  }
  else {
    pending = state;
  }

  if (millis() - lastPrint >= PRINT_INTERVAL) {
    lastPrint = millis();

    Serial.print("LDR: ");
    Serial.print(v);

    Serial.print(" | State: ");
    Serial.print(stateName(state));

    Serial.print(" | Target: ");
    Serial.print(stateName(target));

    Serial.print(" | LEDs on: ");
    Serial.print(ledsFor(state));

    if (v < 3 || v > 1020) {
      Serial.print(" | CHECK SENSOR WIRING");
    }

    Serial.println();
  }

  delay(50);
}
