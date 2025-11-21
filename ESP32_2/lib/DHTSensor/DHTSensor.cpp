#include "DHTSensor.h"

DHTSensor::DHTSensor(uint8_t dhtPin, uint8_t dhtType) : pin(dhtPin), dht(dhtPin, dhtType) {}

void DHTSensor::begin() {
  dht.begin();
}

float DHTSensor::readTemperature() {
  return dht.readTemperature();
}

float DHTSensor::readHumidity() {
  return dht.readHumidity();
}
