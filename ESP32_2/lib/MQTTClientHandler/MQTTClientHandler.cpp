#include "MQTTClientHandler.h"

MQTTClientHandler::MQTTClientHandler(const String& id) : mqttClient(espClient), clientId(id) {}

void MQTTClientHandler::connectWiFi(const char* ssid, const char* password) {
  Serial.print("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void MQTTClientHandler::connectMQTT(const char* broker, int port, MQTT_CALLBACK_SIGNATURE) {
  mqttClient.setServer(broker, port);
  mqttClient.setCallback(callback);
  while (!mqttClient.connected()) {
    Serial.print("Connecting to MQTT...");
    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("connected!");
    } else {
      Serial.print("failed, rc=");
      Serial.println(mqttClient.state());
      delay(2000);
    }
  }
}

void MQTTClientHandler::publishMessage(const char* topic, const String& payload) {
  if (mqttClient.connected()) {
    mqttClient.publish(topic, payload.c_str());
  }
}

void MQTTClientHandler::subscribeTopic(const char* topic) {
  if (mqttClient.connected()) {
    mqttClient.subscribe(topic);
    Serial.print("Subscribed to topic: ");
    Serial.println(topic);
  }
}

void MQTTClientHandler::loop() {
  mqttClient.loop();
}
