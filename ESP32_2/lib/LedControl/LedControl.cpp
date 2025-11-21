#include "LedControl.h"

LedControl::LedControl(int pin1, int pin2, int pin3) {
  ledPins[0] = pin1;
  ledPins[1] = pin2;
  ledPins[2] = pin3;
  for (int i = 0; i < 3; i++) ledStates[i] = false;
}

void LedControl::begin() {
  for (int i = 0; i < 3; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
}

void LedControl::setLed(int index, bool state) {
  if (index < 1 || index > 3) return;
  ledStates[index - 1] = state;
  digitalWrite(ledPins[index - 1], state ? HIGH : LOW);
}

String LedControl::getStatus(int index) {
  if (index < 1 || index > 3) return "UNKNOWN";
  return ledStates[index - 1] ? "ON" : "OFF";
}
