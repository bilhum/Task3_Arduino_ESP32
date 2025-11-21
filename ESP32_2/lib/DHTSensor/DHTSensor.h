#ifndef DHT_SENSOR_H
#define DHT_SENSOR_H

#include <Arduino.h>
#include <DHT.h>

class DHTSensor {
  private:
    uint8_t pin;
    DHT dht;

  public:
    DHTSensor(uint8_t dhtPin, uint8_t dhtType = DHT22);
    void begin();
    float readTemperature();
    float readHumidity();
};

#endif
