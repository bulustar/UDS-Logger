
//#include <TinyGPSPlus.h>
#include <NMEAGPS.h>
//#include "NeoTime.h"
//#include <SoftwareSerial.h>
#include "config.h"
#include "SDcard.h"
#include "myRTC.h"
#include "BToothLE.h"

/***********************************************************************************************/
/****         Serial port selection for GPS                                                 ****/

/* Notes:
 *  Uno R4 : use the extra built-in HardwareSerial port
 *  For SW serial : any pin can be used for TX, but only the following pins can be used for RX:
 *  D0, D1, D2, D3, D8, D14, D15, A1, A2, A3, A4, A5
*/
#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
  #define GPSPORT Serial1
  //#define GPSPORT SoftwareSerial
  //static const int RXPin = 3, TXPin = 4;
  //SoftwareSerial GPSPORT(RXPin, TXPin);
#elif defined(ARDUINO_ESP32_DEV)
  #define RXD2 16
  #define TXD2 17
//  HardwareSerial GPSPORT(2);
  #define GPSPORT Serial2
#endif
/***********************************************************************************************/

static NMEAGPS gps;           // This parses received characters
gps_fix fix;                  // This contains all the parsed pieces
static const int32_t          zone_hours   = 9L; // KOREA
static const int32_t          zone_minutes =  0L; // usually zero
static const NeoGPS::clock_t  zone_offset  =
                                zone_hours   * NeoGPS::SECONDS_PER_HOUR +
                                zone_minutes * NeoGPS::SECONDS_PER_MINUTE;

static char dateBufr[9];   //"YYYYMMDD" + null terminator
static char timeBufr[9];   //"HH:MM:SS" + null terminator
  
void GPS_init() {
#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
  GPSPORT.begin(GPS_BAUD);
#elif defined(ARDUINO_ESP32_DEV)
  GPSPORT.begin(GPS_BAUD, SERIAL_8N1, RXD2, TXD2 );
#endif
  delay(100);
}

void adjustTime( NeoGPS::time_t & dt )
{
  NeoGPS::clock_t seconds = dt; // convert date/time structure to seconds
  seconds += zone_offset;       //  First, offset from UTC to the local timezone
  dt = seconds;                 // convert seconds back to a date/time structure
}

void saveGPSInfo() {
  String data;

  data += "Sats: ";
  if (fix.valid.satellites) {
    data += fix.satellites;
  } else {
    data += "***";
  }
  
  data += " Lat/Long: "; 
  if (fix.valid.location) {
    data += String(fix.latitude(), 6);
    data += " ";
    data += String(fix.longitude(), 6);
  } else {
    data += "***";
  }
  
  data += " Date/Time: ";
  if (fix.valid.date) {
    data += fix.dateTime.year;
    data += "/";
    data += fix.dateTime.month;
    data += ("/");
    data += fix.dateTime.date;
  } else {
    data += "***";
  }

  data += " ";
  if (fix.valid.time) {
    data += fix.dateTime.hours;
    data += ":";
    data += fix.dateTime.minutes;
    data += ":";
    data += fix.dateTime.seconds;
  } else {
    data += "***";
  }

   data += " Spd: ";
   if (fix.valid.speed) {
    data += String(fix.speed_kph(), 0);
   } else {
    data += "***";
  }

   data += " Alt: ";
   if (fix.valid.altitude) {
    data += String(fix.altitude(), 0);
   } else {
    data += "***";
  }
  mySDWrite(readDateTime()+" "+data);
//  BT_loop(data);
  DEBUG_PRINTLN(data);
}

void readGPS() {
  while (gps.available(GPSPORT)) {
//    while (gps.available(Serial2)) {
//  while (GPSPORT.available()) {
    fix = gps.read();
    if (fix.valid.time && fix.valid.date) {
      adjustTime( fix.dateTime );
    }
      saveGPSInfo();
   }
  //saveGPSInfo();
}
