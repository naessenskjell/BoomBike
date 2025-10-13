// Connect to the BoomBike via BLE
// Read data from the bike and make it available to other components
// by Kjell

#ifndef BOOMBIKEBLE_H
#define BOOMBIKEBLE_H

#include <Arduino.h>
#include <NimBLEDevice.h>
#include <map>

class BoomBikeBLE {
private:
    String deviceName;
    std::map<String, NimBLEService*> services;
    NimBLEServer* pServer;

public:
    BoomBikeBLE(String deviceName = "");
    void begin();

    // Service and Characteristic management (Act as server)
    void addService(String serviceUUID);
    void addCharacteristic(String serviceUUID, String CharUUID, String value="", uint32_t properties = NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::WRITE, uint16_t max_len = BLE_ATT_ATTR_MAX_LEN);
    void setCharacteristicValue(String serviceUUID, String CharUUID, String value);
    void startAdvertising();
};

#endif // BOOMBIKEBLE_H
