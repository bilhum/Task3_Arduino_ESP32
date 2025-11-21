#include "UltrasonicSensor.h"

UltrasonicSensor::UltrasonicSensor(uint8_t trig, uint8_t echo, unsigned long intervalMs) {
    trigPin = trig;
    echoPin = echo;
    interval = intervalMs;
    lastReadTime = 0;
    distance = 0.0;
}

void UltrasonicSensor::begin() {
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    digitalWrite(trigPin, LOW);
}

void UltrasonicSensor::update() {
    unsigned long currentMillis = millis();
    if (currentMillis - lastReadTime >= interval) {
        lastReadTime = currentMillis;

        // Trigger sensor
        digitalWrite(trigPin, LOW);
        delayMicroseconds(2);
        digitalWrite(trigPin, HIGH);
        delayMicroseconds(10);
        digitalWrite(trigPin, LOW);

        // Baca durasi echo
        unsigned long duration = pulseIn(echoPin, HIGH, 30000); // timeout 30ms
        
        // Hitung jarak dalam cm
        if (duration == 0) {
            distance = -1; // objek terlalu jauh atau tidak terbaca
        } else {
            distance = duration * 0.0343 / 2.0;
        }
    }
}

float UltrasonicSensor::getDistance() {
    return distance;
}
