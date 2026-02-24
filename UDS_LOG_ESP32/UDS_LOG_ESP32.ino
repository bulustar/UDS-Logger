/*
CAN UDS OBD, SD card datalogger
 This example shows how to log data from Car OBD port
 to an SD card using the SD library.
 The circuit:
 * Data on OBD port, UDS
 * SD card attached to SPI bus (MOSI: pin11, MISO: pin12, CLK: pin13, CS: pin4)
 */

#include "RTC.h"
#include <SdFat.h>
#include "Config.h"
#include "SDcard.h"
#include "CAN_UDS.h"
#include "myRTC.h"
#include "PowerManage.h"
#include "GPS.h"
#include "BToothLE.h"


uint32_t currentTime = 0;
uint32_t previousTime = 0;
uint16_t cycleTime = 0;
uint32_t GPSTime = 0;
uint32_t UDSTime = 0;
bool flgRTCupdate = false;

void setup() {
  Serial.begin(115200);
#ifdef DEBUG_SERIAL
  while (!Serial);
#endif

  RTC_init();
  myMCP_init();
  SD_init();
  power_init();
  GPS_init();
  BT_init();
}

void loop() {

  if (!flgRTCupdate) {
    flgRTCupdate = RTC_adjust();
  }

  if ((int32_t)(currentTime-UDSTime) > 0 ) { // 1Hz
    UDSTime = currentTime + 200000;
//    readUDSdata();
//  readOBD2data();
  }

  readGPS(); //periodically updated by NeoGPS, about 1000ms

  BT_loop();

  if ((int32_t)(currentTime-GPSTime) > 0 ) { // 1Hz
    GPSTime = currentTime + 1000000;
  //  readGPS();
//  sendBT();
//  BT_loop();
 //   DEBUG_PRINTLN(readDateTime());
  }

//  checkPower();
//  DEGUG_PRINT_VAR(cycleTime);
  if (Serial.available()&& Serial.read() >= 0) {
  //  file.close(); // Close file and stop.
    Serial.println(F("Stop logging"));
    while (true) {}
  }

  while(1) {
    currentTime = micros();
    cycleTime = currentTime - previousTime;
     break;  
  }
  previousTime = currentTime;

}
