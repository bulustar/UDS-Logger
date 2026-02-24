#include <ArduinoBLE.h>
#include "config.h"

extern uint32_t currentTime;
static uint32_t BTTime = 0;

/* See the following for generating UUIDs: https://www.uuidgenerator.net */
/* A Version 1 UUID is a universally unique identifier
    that is generated using a timestamp and the MAC address of the computer on which it was generated. */
/* already created for this project with Version 1 UUID, Version 4 is recomended using a secure random number
0daa34f0-10b6-11f1-8de9-0242ac120002  for Service
0daa37f2-10b6-11f1-8de9-0242ac120002  for 1st Characteristic
0daa38ba-10b6-11f1-8de9-0242ac120002  for 2nd Characteristic
0daa395a-10b6-11f1-8de9-0242ac120002  for 3rd ...
0daa39f0-10b6-11f1-8de9-0242ac120002  for ...
0daa3a90-10b6-11f1-8de9-0242ac120002
0daa3bd0-10b6-11f1-8de9-0242ac120002
0daa3c66-10b6-11f1-8de9-0242ac120002
0daa3cfc-10b6-11f1-8de9-0242ac120002
0daa3d9c-10b6-11f1-8de9-0242ac120002
*/

BLEService customService("0daa34f0-10b6-11f1-8de9-0242ac120002"); //BLE service
BLEIntCharacteristic integerChar("0daa37f2-10b6-11f1-8de9-0242ac120002", BLERead | BLENotify);
BLEFloatCharacteristic floatChar("0daa38ba-10b6-11f1-8de9-0242ac120002", BLERead | BLENotify);
BLEStringCharacteristic stringChar("0daa395a-10b6-11f1-8de9-0242ac120002", BLERead | BLENotify, 20);

void BT_init() {
    if (!BLE.begin()) {
    DEBUG_PRINTLN("starting BLE failed!");
  //  while (1);
  }
  BLE.setLocalName("CAN_UDS_LOG");                 // Set a local name for BLE
  BLE.setAdvertisedService(customService);           // add the service UUID
  customService.addCharacteristic(integerChar); // add the string characteristic
  customService.addCharacteristic(floatChar); // add the string characteristic
  customService.addCharacteristic(stringChar); // add the string characteristic
  BLE.addService(customService);                     // Add the battery service
  integerChar.writeValue(0);
  floatChar.writeValue(3.14159);
  stringChar.writeValue("Hello");       // set initial value for this characteristic
 
  BLE.advertise(); // start advertising
  DEBUG_PRINTLN("Bluetooth® device active, waiting for connections...");
}

uint16_t i=0;
float j = 3.141592;
const char* h = "Hello678901234567890";

void BT_loop() {

  BLEDevice central = BLE.central();  // wait for a Bluetooth® Low Energy central
  
  if ((int32_t)(currentTime-BTTime) > 0 ) { // 1Hz
    BTTime = currentTime + 1000000;
    if (central) {  // if a central is connected to the peripheral:
      DEBUG_PRINT("Connected to central: ");  // print the central's BT address:
      DEBUG_PRINTLN(central.address());

      if (central.connected()) {
        integerChar.writeValue(i++);
        floatChar.writeValue(j);
        stringChar.writeValue(h);  // update characteristic
        DEBUG_PRINTLN(i);
      }
    } else {
      DEBUG_PRINTLN("Disconnected from central: ");
    }
  } else {
    ;
  }
}
