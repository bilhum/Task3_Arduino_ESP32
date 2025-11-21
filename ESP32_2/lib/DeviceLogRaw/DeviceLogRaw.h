#ifndef DEVICE_LOG_RAW_H
#define DEVICE_LOG_RAW_H

#include <Arduino.h>
#include <ArduinoJson.h>

struct DeviceLogRaw {
  String device_id;
  float temperature;
  float humidity;
  String led1_status;
  String led2_status;
  String led3_status;
  String timestamp;

  String toJSON() const {
    StaticJsonDocument<256> doc;
    doc["device_id"] = device_id;
    doc["temperature"] = temperature;
    doc["humidity"] = humidity;
    doc["led1"] = led1_status;
    doc["led2"] = led2_status;
    doc["led3"] = led3_status;
    doc["timestamp"] = timestamp;

    String output;
    serializeJson(doc, output);
    return output;
  }
};

#endif
