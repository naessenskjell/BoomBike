// BoomBike Gateway
// Receive data from the bike over BLE
// Send data to the server over WiFi using MQTT

#include "BoomBikeMQTT.h"
#include "BoomBikeJSON.h"


// Network credentials
const char* ssid = "BoomBike";
const char* password = "KjellKjell";

// MQTT broker address
const char* mqtt_server = "192.168.137.1";
BoomBikeMQTT bikeMQTT(ssid, password, mqtt_server);

// Data handling
BoomBikeJSON bikeJSON;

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
    bikeJSON.addData("speed", 24);
    bikeJSON.addData("temperature", 18.5);
    bikeJSON.addData("battery", 75);
    bikeMQTT.publishMessage("bike/data", bikeJSON.toString());
    bikeJSON.clear();
  }
}
