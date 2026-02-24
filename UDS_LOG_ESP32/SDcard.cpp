/*
  CAN UDS OBD, SD card datalogger

 This example shows how to log data from Car OBD port
 to an SD card using the SD library.

 The circuit:
 * Data on OBD port, UDS
 * SD card attached to SPI bus (MOSI: pin11, MISO: pin12, CLK: pin13, CS: pin4)
 */

#include <SPI.h>
#include <SdFat.h>
#include "myRTC.h"
#include "config.h"

#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
#include "RTC.h"
#define SD_CS_PIN 4             // SD 카드 CS 핀
extern RTCTime DateTime;
#elif defined(ARDUINO_ESP32_DEV)
#include <ESP32Time.h>
#define SD_CS_PIN 5
extern ESP32Time rtc;
#endif
#define MAX_FILE_SIZE 1000000  // 최대 파일 크기 (바이트)

SdFat sd;                 // supports long filenames (LFN), up to 255 charaters long 
//SdFile dataFile;
SdFile file;
char fileName[20];        // "YYYYMMDD_HHMMSS.txt" format needs 19 characters + 1 null terminator

void dateTime(uint16_t* date, uint16_t* time) {
#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
  RTC.getTime(DateTime); // Get current time from RTC
  *date = FAT_DATE(DateTime.getYear(), Month2int(DateTime.getMonth()), DateTime.getDayOfMonth()); 
  *time = FAT_TIME(DateTime.getHour(), DateTime.getMinutes(), DateTime.getSeconds());
#elif defined(ARDUINO_ESP32_DEV)
  *date = FAT_DATE(rtc.getYear(), rtc.getMonth(), rtc.getDay()); 
  *time = FAT_TIME(rtc.getHour(true), rtc.getMinute(), rtc.getSecond());
#endif
}

void SD_init() {
  if (!sd.begin(SD_CS_PIN, SD_SCK_MHZ(16))) {
    DEBUG_PRINTLN(F("SD Card failed, or not present"));
    // while (1);
  } else {
  sprintf(fileName,"%s.txt", readDateTime().c_str()); // c_str() converts the contents of a String as a C-style
    if (!file.open(fileName, O_WRONLY | O_CREAT | O_EXCL)) {
      DEBUG_PRINTLN(F("file creat error : "));
      DEBUG_PRINTLN(fileName);
    } else {
      file.close();
      DEBUG_PRINT(F("Data will be saved to: "));
      DEBUG_PRINTLN(fileName);
    }
  }
}

void  mySDWrite(String data) {
  // note that only one file can be open at a time, so you have to close this one before opening another.
  SdFile::dateTimeCallback(dateTime);       // set date and time to file
//  file = sd.open(filename, FILE_WRITE);
//  if (file) {
  if (file.open(fileName, FILE_WRITE)) {                           // if the file is available, write to it:
    file.println(data);
    file.close();
  } else {                                  // if the file isn't open, pop up an error:
    DEBUG_PRINTLN(F("error opening log file"));
    file.close();
  }
}
