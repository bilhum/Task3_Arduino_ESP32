#ifndef MQTT_CLIENT_HANDLER_H
#define MQTT_CLIENT_HANDLER_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

class MQTTClientHandler {
  private:
    WiFiClient espClient;
    PubSubClient mqttClient;
    String clientId;

  public:
    MQTTClientHandler(const String& id);
    void connectWiFi(const char* ssid, const char* password);
    void connectMQTT(const char* broker, int port, MQTT_CALLBACK_SIGNATURE);
    void publishMessage(const char* topic, const String& payload);
    void subscribeTopic(const char* topic);
    void loop();
};

#endif
