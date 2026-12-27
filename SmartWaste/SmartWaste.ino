// Smart Waste | Sivasahoo | ESP32 DevKit tabletop demonstrator
// Fit the ECHO divider and use separate servo power. See hardware/connections.md.
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

constexpr uint8_t TRIG_PIN = 5, ECHO_PIN = 18, LED_PIN = 2, IR_PIN = 27;
constexpr uint8_t SERVO_PIN = 13, BUZZER_PIN = 25, OLED_ADDR = 0x3C;
constexpr float EMPTY_CM = 80, FULL_CM = 5;
constexpr int COLLECT_ON = 80, COLLECT_OFF = 70;
constexpr int CLOSED_ANGLE = 30, OPEN_ANGLE = 115;
constexpr uint32_t HOLD_MS = 3000, SETTLE_MS = 1200, PING_MS = 200;
static_assert(EMPTY_CM > FULL_CM && FULL_CM >= 2 && EMPTY_CM <= 400, "Check bin depth");
static_assert(COLLECT_OFF < COLLECT_ON, "Check thresholds");

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Servo lid;
bool screen = false, lidOpen = false, collect = false, fault = false;
int fillPercent = -1;
uint32_t closedAt = 0, lastSeen = 0, lastPing = 0, lastReport = 0;
uint8_t attempts = 0, valid = 0;
float gaps[3];

void updateLid(uint32_t now) {
  static bool detected = false;
  static uint32_t detectedAt = 0;
  const bool hand = digitalRead(IR_PIN) == LOW;
  if (hand) {
    if (!detected) detectedAt = now;
    lastSeen = now;
    if (!lidOpen && now - detectedAt >= 60) {
      lidOpen = true;
      lid.write(OPEN_ANGLE);
      attempts = valid = 0;
      fillPercent = -1;
    }
  } else if (lidOpen && now - lastSeen >= HOLD_MS) {
    lidOpen = false;
    lid.write(CLOSED_ANGLE);
    closedAt = now;
  }
  detected = hand;
}

void sampleBin() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  const float gap = pulseIn(ECHO_PIN, HIGH, 26000UL) * 0.01715f;
  if (gap >= 2 && gap <= EMPTY_CM + 10 && gap <= 400) gaps[valid++] = gap;
  if (++attempts < 3) return;
  attempts = 0;
  fault = valid < 2;
  if (fault) {
    fillPercent = -1;
  } else {
    float distance = (gaps[0] + gaps[1]) / 2;
    if (valid == 3) {
      // Median of three rejects a single stray reflection.
      float a = gaps[0], b = gaps[1], c = gaps[2];
      if (a > b) { float tmp = a; a = b; b = tmp; }
      if (b > c) b = c;
      distance = a > b ? a : b;
    }
    float pct = 100.0f * (EMPTY_CM - distance) / (EMPTY_CM - FULL_CM);
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    fillPercent = (int)(pct + 0.5f);
    if (fillPercent >= COLLECT_ON) collect = true;
    if (fillPercent <= COLLECT_OFF) collect = false;
  }
  valid = 0;
}

void report() {
  const char *status = lidOpen ? "LID OPEN" : fault ? "ECHO FAULT" :
                       fillPercent < 0 ? "CHECKING" : collect ? "COLLECT" : "NORMAL";
  char value[16] = "Fill --";
  if (fillPercent >= 0) snprintf(value, sizeof value, "Fill %d%%", fillPercent);
  Serial.printf("%s | %s | lid command=%s\n", status, value, lidOpen ? "OPEN" : "CLOSED");
  if (!screen) return;
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(0, 0);
  oled.print(status);
  oled.setCursor(0, 23);
  oled.print(value);
  oled.drawRect(0, 48, 128, 14, SSD1306_WHITE);
  if (fillPercent > 0) oled.fillRect(2, 50, fillPercent * 124 / 100, 10, SSD1306_WHITE);
  oled.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  lid.setPeriodHertz(50);
  lid.attach(SERVO_PIN, 1000, 2000);
  lid.write(CLOSED_ANGLE);
  closedAt = millis();
  Wire.begin(21, 22);
  Wire.beginTransmission(OLED_ADDR);
  if (Wire.endTransmission() == 0) {
    screen = oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR, true, false);
  }
  if (screen) oled.setTextColor(SSD1306_WHITE);
  else Serial.println("No OLED. Using serial output.");
}

void loop() {
  const uint32_t now = millis();
  updateLid(now);
  if (!lidOpen && now - closedAt >= SETTLE_MS && now - lastPing >= PING_MS) {
    lastPing = now;
    sampleBin();
  }
  const bool alert = collect && fillPercent >= 0 && !fault;
  digitalWrite(LED_PIN, (fault ? (now / 250) % 2 : alert) ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, alert && now % 10000UL < 150 ? HIGH : LOW);
  if (now - lastReport >= 300) {
    lastReport = now;
    report();
  }
  delay(2);
}
