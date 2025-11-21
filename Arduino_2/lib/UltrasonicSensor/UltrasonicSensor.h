#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include <Arduino.h>

class UltrasonicSensor {
private:
    uint8_t trigPin;
    uint8_t echoPin;
    unsigned long lastReadTime;
    unsigned long interval; // waktu interval pembacaan dalam ms
    float distance;

public:
    UltrasonicSensor(uint8_t trig, uint8_t echo, unsigned long intervalMs = 100);
    void begin();
    void update();
    float getDistance(); // dalam cm
};

#endif
