// Bench PSU controller skeleton (ESP32, Arduino framework)
// Pins and scaling are placeholders: set them to match your schematic.

#include <Arduino.h>

// Pin assignments (placeholders)
const int PIN_VSENSE = 34;   // ADC: output voltage divider
const int PIN_ISENSE = 35;   // ADC: current sense amplifier
const int PIN_PWM    = 25;   // PWM to buck controller / reference
const int PIN_ENABLE = 26;   // Output enable

// Setpoints
float vSet = 5.0f;   // volts
float iLimit = 1.0f; // amps

// Scaling (calibrate against a multimeter)
const float V_SCALE = 36.0f / 4095.0f;
const float I_SCALE = 5.0f / 4095.0f;

// Safety limits
const float V_MAX = 36.0f;
const float I_MAX = 5.0f;

float readVoltage() { return analogRead(PIN_VSENSE) * V_SCALE; }
float readCurrent() { return analogRead(PIN_ISENSE) * I_SCALE; }

void setOutput(bool on) { digitalWrite(PIN_ENABLE, on ? HIGH : LOW); }

void setup() {
  Serial.begin(115200);
  pinMode(PIN_ENABLE, OUTPUT);
  setOutput(false);
  ledcSetup(0, 20000, 10);  // channel 0, 20 kHz, 10-bit
  ledcAttachPin(PIN_PWM, 0);
}

void loop() {
  float v = readVoltage();
  float i = readCurrent();

  // Protection: shut the output off on overvoltage or overcurrent
  if (v > V_MAX || i > I_MAX) {
    setOutput(false);
  }

  // Simple setpoint: map vSet to PWM duty (replace with real control loop)
  int duty = (int)(constrain(vSet / V_MAX, 0.0f, 1.0f) * 1023);
  ledcWrite(0, duty);

  Serial.printf("V=%.2f I=%.2f set=%.2f limit=%.2f\n", v, i, vSet, iLimit);
  delay(200);
}
