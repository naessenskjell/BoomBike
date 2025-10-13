// BoomBike Gateway
// Receive data from the bike over BLE
// Send data to the server over WiFi using MQTT

#include "BoomBikeMQTT.h"
#include "BoomBikeJSON.h"
#include "BoomBikeUltrasonic.h"
#include "BoomBikeBLE.h"
#include <Arduino.h>


// Network credentials
const char* ssid = "BoomBike";
const char* password = "KjellKjell";

// MQTT broker address
const char* mqtt_server = "192.168.137.1";
BoomBikeMQTT bikeMQTT(ssid, password, mqtt_server);

// BLE communication
BoomBikeBLE bikeBLE("BoomBike-Gateway");

// Data handling
BoomBikeJSON bikeJSON;

// Ultrasonic sensor on pins 8 (trigger) and 9 (echo)
BoomBikeUltrasonic ultrasonic(8, 9);

void setup() {
  Serial.begin(115200);
  Serial.println("Starting BoomBike Gateway...");

  bikeBLE.begin();

  bikeBLE.addService("ABCD");
  bikeBLE.addCharacteristic("ABCD", "1234"); // default properties: read and write; default max_len: 512
  bikeBLE.setCharacteristicValue("ABCD", "1234", "Example Value");

  bikeBLE.addCharacteristic("0001", "0123", "Initial Value", NIMBLE_PROPERTY::READ, 128); // example of custom properties and max_len
  bikeBLE.addCharacteristic("0001", "AABB", "Hello from BoomBike Gateway", NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::WRITE, 128);
  bikeBLE.addCharacteristic("0002", "C047", "0", NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY, 10);

  bikeBLE.startAdvertising();

  //bikeMQTT.begin();
  //ultrasonic.enablePassDetection();
  //ultrasonic.setTimeResolution(50); // read every 50 ms
}

void loop() {
  bikeBLE.setCharacteristicValue("0002", "C047", String(millis() / 1000).c_str());
  delay(1000);

  // // No blocking work here — everything is event-driven
  // // send a message every 10 seconds
  // static unsigned long lastMsgTime = 0;
  // if (millis() - lastMsgTime > 10000) {
  //   Serial.println("Publishing MQTT message...");
  //   lastMsgTime = millis();
  //   bikeJSON.addData("speed", 24);
  //   bikeJSON.addData("temperature", 18.5);
  //   bikeJSON.addData("battery", 75);
  //   bikeMQTT.publishMessage("bike/data", bikeJSON.toString());
  //   bikeJSON.clear();
  // }

  // // Check for a pass event from the ultrasonic sensor
  // if (ultrasonic.checkForPass()) {
  //   Serial.println("Pass detected!");
  //   bikeJSON.addData("event", "pass");
  //   bikeMQTT.publishMessage("bike/data", bikeJSON.toString()); // immediately publish instead of batching
  //   bikeJSON.clear();
  // }

  // // send distance data every second
  // static unsigned long lastDistanceTime = 0;
  // if (millis() - lastDistanceTime > 1000) {
  //   lastDistanceTime = millis();
  //   float distance = ultrasonic.readDistance();
  //   bikeJSON.addData("distance", distance);
  //   bikeMQTT.publishMessage("bike/data", bikeJSON.toString());
  //   bikeJSON.clear();
  // }
}
