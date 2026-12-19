#include <Arduino.h>
#include <math.h>

const byte RED_LED = 8;
const byte GREEN_LED = 9;
const float DARK = 0.0f; // Replace with measured dark offset in ADC counts.
const float SIGNAL_THRESHOLD = 0.005f; // Illustrative absorbance threshold only.
const float PATH_CM = 1.0f;
const float EPSILON = 4000.0f; // Approximate at 278 nm, L/(mol cm).
float blank = 0;

void lights(bool red, bool green) {
  digitalWrite(RED_LED, red);
  digitalWrite(GREEN_LED, green);
}

float intensity() {
  unsigned long sum = 0;
  for (byte i = 0; i < 32; ++i) {
    int adc = analogRead(A0);
    if (adc == 0 || adc == 1023) return -1;
    sum += adc;
    delay(5);
  }
  return sum / 32.0f - DARK;
}

void setup() {
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  lights(false, false);
  Serial.begin(9600);
  Serial.println(F("Insert blank and send B. Insert sample and send M."));
}

void loop() {
  if (!Serial.available()) return;
  int cmd = Serial.read();
  bool calibrate = cmd == 'B' || cmd == 'b';
  if (!calibrate && cmd != 'M' && cmd != 'm') return;
  lights(false, false);
  if (!calibrate && blank <= 0) {
    Serial.println(F("Send B with a water blank first."));
    return;
  }
  float sample = intensity();
  if (sample <= 0) {
    blank = 0;
    Serial.println(F("Invalid or clipped detector reading. Check sensor and repeat B."));
    return;
  }
  if (calibrate) {
    blank = sample;
    Serial.print(F("Blank counts: "));
    Serial.println(blank);
    return;
  }
  float absorbance = log10(blank / sample);
  Serial.print(F("Sample counts: "));
  Serial.println(sample);
  Serial.print(F("Absorbance: "));
  Serial.println(absorbance, 6);
  if (absorbance < -SIGNAL_THRESHOLD) {
    blank = 0;
    Serial.println(F("Sample brighter than blank. Check alignment and repeat B."));
    return;
  }
  bool signal = absorbance > SIGNAL_THRESHOLD;
  lights(signal, !signal);
  if (signal) {
    Serial.print(F("UV signal. Apparent BPA equivalent (ug/L): "));
    Serial.println(absorbance * 228290000.0f / (EPSILON * PATH_CM), 2);
  } else {
    Serial.println(F("Below UV threshold."));
  }
}
