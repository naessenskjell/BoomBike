// BoomBike Gateway
// Receive data from the bike over BLE
// Send data to the server over WiFi using MQTT

#include "BoomBikeMQTT.h"


// Network credentials
const char* ssid = "BoomBike";
const char* password = "KjellKjell";

// MQTT broker address
const char* mqtt_server = "192.168.137.1";

BoomBikeMQTT bikeMQTT(ssid, password, mqtt_server);


void setup() {
  Serial.begin(115200);
  Serial.println("Starting BoomBike Gateway...");
  bikeMQTT.begin();
}

void loop() {
  // No blocking work here — everything is event-driven
  // send a message every 10 seconds
  static unsigned long lastMsgTime = 0;
  if (millis() - lastMsgTime > 10000) {
    Serial.println("Publishing MQTT message...");
    lastMsgTime = millis();
    bikeMQTT.publishMessage("bike/data", "Hello from BoomBike Gateway");
  }
}
