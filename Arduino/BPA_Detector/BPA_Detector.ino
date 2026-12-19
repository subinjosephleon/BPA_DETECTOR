#include <Wire.h>
#include <math.h>

// Bench demonstration only. Replace the synthetic model with measured calibration.
const byte UV[] = {4, 5, 6};  // 255, 278, 310 nm driver enables
const byte RED = 8, GREEN = 9, YELLOW = 10, CLOSED = 7;
const byte ADS_ADDRESS = 0x48;
float blank[3];
bool ready = false;

void off() {
  for (byte i=0; i<3; i++) digitalWrite(UV[i], LOW);
}

void light(byte pin) {
  digitalWrite(RED, pin == RED);
  digitalWrite(GREEN, pin == GREEN);
  digitalWrite(YELLOW, pin == YELLOW);
}

bool conversion(float &value) {
  if (digitalRead(CLOSED) != LOW) return false;
  Wire.beginTransmission(ADS_ADDRESS);
  Wire.write(1);
  Wire.write(0xC3); // single-shot AIN0 to GND, +/-4.096 V
  Wire.write(0x83); // 128 SPS, comparator disabled
  if (Wire.endTransmission() != 0) return false;
  delay(12);
  Wire.beginTransmission(ADS_ADDRESS);
  Wire.write(0);
  if (Wire.endTransmission() != 0 || Wire.requestFrom(ADS_ADDRESS, (byte)2) != 2) return false;
  uint16_t raw = (uint16_t)Wire.read() << 8;
  raw |= Wire.read();
  if (raw >= 32767 || digitalRead(CLOSED) != LOW) return false;
  value = raw;
  return true;
}

bool average(float &out) {
  float sum = 0, v;
  for (byte j=0; j<8; j++) {
    if (!conversion(v)) return false;
    sum += v;
  }
  out = sum / 8;
  return true;
}

bool scan(float *out) {
  float dark;
  off();
  delay(30);
  if (!average(dark)) return false;
  for (byte i=0; i<3; i++) {
    if (digitalRead(CLOSED) != LOW) return false;
    digitalWrite(UV[i], HIGH);
    delay(30);
    bool ok = average(out[i]);
    off();
    if (!ok) return false;
    out[i] -= dark;
    if (out[i] < 100) return false;
  }
  return true;
}

byte classify(float a, float b, float c) {
  float corrected = b - 0.5f*(a+c);
  float residual = a-c-0.23f*corrected/0.865f;
  if (a < -0.005f || b < -0.005f || c < -0.005f ||
      corrected < -0.005f || fabs(residual) > 0.003f) return YELLOW;
  return corrected > 0.005f ? RED : GREEN;
}

void setup() {
  for (byte i=0; i<3; i++) pinMode(UV[i], OUTPUT);
  off();
  pinMode(CLOSED, INPUT_PULLUP);
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  light(0);
  Wire.begin();
  #ifdef WIRE_HAS_TIMEOUT
  Wire.setWireTimeout(25000, true);
  #endif
  Serial.begin(9600);
  Serial.println(F("DEMO ONLY. B = matched process blank, M = sample."));
}

void loop() {
  if (!Serial.available()) return;
  int cmd = Serial.read();
  bool ref = cmd == 'B' || cmd == 'b';
  if (!ref && cmd != 'M' && cmd != 'm') return;
  light(0);
  float s[3];
  if ((!ref && !ready) || !scan(s)) {
    off();
    ready = false;
    light(YELLOW);
    Serial.println(F("Check lid, ADC and intensity. Repeat B."));
    return;
  }
  if (ref) {
    for (byte i=0; i<3; i++) blank[i] = s[i];
    ready = true;
    Serial.println(F("Blank stored. Send M for sample."));
    return;
  }
  Serial.print(F("A255 A278 A310: "));
  for (byte i=0; i<3; i++) {
    s[i] = log10(blank[i]/s[i]);
    Serial.print(s[i], 6);
    Serial.print(' ');
  }
  Serial.print(F(" corrected: "));
  Serial.println(s[1]-0.5f*(s[0]+s[2]), 6);
  byte result = classify(s[0],s[1],s[2]);
  light(result);
  if (result == YELLOW) Serial.println(F("Inconclusive spectrum"));
  else if (result == RED) Serial.println(F("BPA-like signal, unconfirmed"));
  else Serial.println(F("Below corrected threshold"));
}
