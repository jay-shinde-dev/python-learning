/*
  ARGUS - Hazard-Response Rover (Wokwi simulation)
  TECHNEX-26 Hack the Hardware | Safety & Disaster Management

  Sense  : flame, gas/smoke, temperature, water
  Decide : NORMAL / WARNING / CRITICAL (+ sensor-fault detection)
  Act    : slow/stop "motors", buzzer, red LED, LCD message, serial event log

  Wokwi stand-ins:
    DHT22 (real build: DHT11) | potentiometer = MQ-2 gas | potentiometer = rain sensor
    pushbutton = flame sensor | two LEDs = left/right motors
*/
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// ---------- Pins ----------
#define PIN_DHT    4
#define PIN_FLAME  27   // button to GND (LOW = flame detected)
#define PIN_GAS    34   // potentiometer (ADC1)
#define PIN_RAIN   35   // potentiometer (ADC1)
#define PIN_BUZZ   13   // active buzzer
#define PIN_LED    14   // red LED
#define PIN_MOT_L  16   // left motor indicator
#define PIN_MOT_R  17   // right motor indicator

// ---------- Thresholds (tune on real hardware) ----------
#define TEMP_WARN   38.0   // deg C
#define TEMP_CRIT   45.0   // DHT11 range tops out at 50 C
#define GAS_WARN    2200   // raw ADC 0-4095 (use baseline x1.3 on real MQ-2)
#define GAS_CRIT    3200   // (baseline x1.8 on real MQ-2)
#define RAIN_WARN   2500
#define CONFIRM_READS 3    // consecutive critical reads needed
#define HOLD_MS     5000   // time to hold a state before easing down

enum State { NORMAL = 0, WARNING = 1, CRITICAL = 2 };
const char* STATE_NAME[] = {"NORMAL  ", "WARNING ", "CRITICAL"};

DHT dht(PIN_DHT, DHT22);
LiquidCrystal_I2C lcd(0x27, 16, 2);

int state = NORMAL;
int critCount = 0;
unsigned long holdStart = 0;
unsigned long lastLog = 0;

int classify(float t, int gas, int rain, bool flame, bool fault) {
  int s = NORMAL;
  if (fault || t >= TEMP_WARN || gas > GAS_WARN || rain > RAIN_WARN) s = WARNING;

  bool crit = flame || (!fault && t >= TEMP_CRIT) || gas > GAS_CRIT;
  critCount = crit ? critCount + 1 : 0;       // debounce: must persist
  if (critCount >= CONFIRM_READS) s = CRITICAL;
  return s;
}

void act(int s) {
  bool blink = (millis() / 500) % 2;
  switch (s) {
    case NORMAL:                                // free movement, all quiet
      digitalWrite(PIN_MOT_L, HIGH); digitalWrite(PIN_MOT_R, HIGH);
      digitalWrite(PIN_LED, LOW);    digitalWrite(PIN_BUZZ, LOW);
      break;
    case WARNING:                               // "slow" (pulsing), beep, blink
      digitalWrite(PIN_MOT_L, blink); digitalWrite(PIN_MOT_R, blink);
      digitalWrite(PIN_LED, blink);   digitalWrite(PIN_BUZZ, blink);
      break;
    case CRITICAL:                              // stop, continuous alarm
      digitalWrite(PIN_MOT_L, LOW);   digitalWrite(PIN_MOT_R, LOW);
      digitalWrite(PIN_LED, HIGH);    digitalWrite(PIN_BUZZ, HIGH);
      break;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_FLAME, INPUT_PULLUP);
  pinMode(PIN_BUZZ, OUTPUT); pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_MOT_L, OUTPUT); pinMode(PIN_MOT_R, OUTPUT);
  dht.begin();
  lcd.init(); lcd.backlight();
  lcd.setCursor(0, 0); lcd.print("ARGUS starting..");
  delay(1000);
  lcd.clear();
  holdStart = millis();
}

void loop() {
  float t = dht.readTemperature();
  bool fault = isnan(t);                        // missing/invalid sensor = uncertain, never "safe"
  int gas  = analogRead(PIN_GAS);
  int rain = analogRead(PIN_RAIN);
  bool flame = (digitalRead(PIN_FLAME) == LOW);

  int raw = classify(t, gas, rain, flame, fault);

  if (raw >= state) {                           // escalate immediately
    if (raw != state) Serial.printf("[%lu ms] EVENT: %s\n", millis(), STATE_NAME[raw]);
    state = raw;
    holdStart = millis();
  } else if (millis() - holdStart > HOLD_MS) {  // ease down only after a calm period
    state = raw;
    Serial.printf("[%lu ms] EVENT: back to %s\n", millis(), STATE_NAME[state]);
    holdStart = millis();
  }

  act(state);

  lcd.setCursor(0, 0); lcd.print(STATE_NAME[state]);
  lcd.setCursor(0, 1);
  if (fault) {
    lcd.print("Sensor fault    ");
  } else {
    lcd.print("T:"); lcd.print(t, 0);
    lcd.print(" G:"); lcd.print(gas / 41);
    lcd.print("   ");
  }

  if (millis() - lastLog > 1000) {              // 1 line per second
    lastLog = millis();
    Serial.printf("t=%lu ms | T=%.1f | gas=%d | rain=%d | flame=%d | %s\n",
                  millis(), t, gas, rain, flame, STATE_NAME[state]);
  }
  delay(100);
}
