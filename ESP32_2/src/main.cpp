#include <Arduino.h>
#include "DHTSensor.h"
#include "LedControl.h"
#include "MQTTClientHandler.h"
#include "DeviceLogRaw.h"

#define WIFI_SSID       "MatadorDev"
#define WIFI_PASS       "bayardulu"
#define MQTT_BROKER     "192.168.0.116"
#define MQTT_PORT       1883

DHTSensor dht(13);             // DHT22 pin
LedControl leds(12, 14, 27);    // LED pins
MQTTClientHandler mqtt("ESP32-01");

unsigned long lastPublish = 0;

// --- Callback MQTT ---
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  msg.trim();

  Serial.printf("Message arrived [%s]: %s\n", topic, msg.c_str());

  if (String(topic) == "esp32/led1") leds.setLed(1, msg.equalsIgnoreCase("ON"));
  else if (String(topic) == "esp32/led2") leds.setLed(2, msg.equalsIgnoreCase("ON"));
  else if (String(topic) == "esp32/led3") leds.setLed(3, msg.equalsIgnoreCase("ON"));
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  leds.begin();

  mqtt.connectWiFi(WIFI_SSID, WIFI_PASS);
  mqtt.connectMQTT(MQTT_BROKER, MQTT_PORT, mqttCallback);

  mqtt.subscribeTopic("esp32/led1");
  mqtt.subscribeTopic("esp32/led2");
  mqtt.subscribeTopic("esp32/led3");

  Serial.println("System ready! Waiting for MQTT control commands...");
}

void loop() {
  mqtt.loop();

  unsigned long now = millis();
  if (now - lastPublish > 3000) {
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    DeviceLogRaw log = {
      "esp32-01",
      temp,
      hum,
      leds.getStatus(1),
      leds.getStatus(2),
      leds.getStatus(3),
      String(now)
    };

    mqtt.publishMessage("esp32/log", log.toJSON());
    Serial.println(log.toJSON());
    lastPublish = now;
  }
}
