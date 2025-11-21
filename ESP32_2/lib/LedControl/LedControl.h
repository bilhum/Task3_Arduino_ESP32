#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include <Arduino.h>

class LedControl {
  private:
    int ledPins[3];
    bool ledStates[3];

  public:
    LedControl(int pin1, int pin2, int pin3);
    void begin();
    void setLed(int index, bool state);
    String getStatus(int index);
};

#endif
