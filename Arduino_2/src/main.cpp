#include <Arduino.h>
#include "UltrasonicSensor.h"

// Inisialisasi sensor: trigPin = 9, echoPin = 10, interval = 1000ms (1 detik)
UltrasonicSensor sensor(9, 10, 1000);

void setup() {
    Serial.begin(9600);
    sensor.begin();

    // Tulis header CSV
    Serial.println("distance_cm,timestamp");
}

void loop() {
    sensor.update();  // sensor akan update hanya setiap interval 1000ms
    float dist = sensor.getDistance();
    unsigned long timestamp = millis(); // waktu dalam ms sejak Arduino mulai

    // Tulis data CSV: distance terlebih dahulu, baru timestamp
    if (dist == -1) {
        Serial.print("NA");
    } else {
        Serial.print(dist, 2);
    }
    Serial.print(",");
    Serial.println(timestamp);

    // Loop cepat, tapi pembacaan sensor diatur oleh class
}
