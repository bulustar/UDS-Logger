#include "Arduino.h"
#include "GPS.h"
#include <NMEAGPS.h>
#include "config.h"

#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
#include "RTC.h"
RTCTime DateTime;
#elif defined(ARDUINO_ESP32_DEV)
#include <ESP32Time.h>
ESP32Time rtc;
#endif

//RTCTime DateTime;
static char dateBuffer[9];   //"YYYYMMDD" + null terminator
static char timeBuffer[9];   //"HH:MM:SS" + null terminator
//extern TinyGPSPlus gps;
extern gps_fix fix;

void RTC_init() {
#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
  RTC.begin();
// please upload the RTC_AutomaticExample sketch,
// then automatically setting the date and time from the computer
// If you need to set the date and time manually, uncoment the following
//  RTCTime startTime(23, Month::JANUARY, 2026, 12, 45, 00, DayOfWeek::FRIDAY, SaveLight::SAVING_TIME_ACTIVE);
//  RTC.setTime(startTime);
#elif defined(ARDUINO_ESP32_DEV)
 rtc.setTime(30, 17, 20, 18, 2+1, 2026);  // 17th Feb 2026 20:17:30
#endif
}

String readDateTime() {   // return date and time as (YYYYMMDD HHMMSS) format
#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
  RTC.getTime(DateTime);
  snprintf(dateBuffer, sizeof(dateBuffer), "%d%02d%02d", DateTime.getYear(), Month2int(DateTime.getMonth()), DateTime.getDayOfMonth());
//  snprintf(timeBuffer, sizeof(timeBuffer), "%02d:%02d:%02d", DateTime.getHour(), DateTime.getMinutes(), DateTime.getSeconds());
  snprintf(timeBuffer, sizeof(timeBuffer), "%02d%02d%02d", DateTime.getHour(), DateTime.getMinutes(), DateTime.getSeconds());
#elif defined(ARDUINO_ESP32_DEV)
  snprintf(dateBuffer, sizeof(dateBuffer), "%d%02d%02d", rtc.getYear(), rtc.getMonth(), rtc.getDay());
  snprintf(timeBuffer, sizeof(timeBuffer), "%02d%02d%02d", rtc.getHour(true), rtc.getMinute(), rtc.getSecond());
#endif
  return (String(dateBuffer) + " " + String(timeBuffer));
}

#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
Month convertMonth(uint8_t s)
{
  if (s == 1) { return Month::JANUARY;   }
  if (s == 2) { return Month::FEBRUARY;  }
  if (s == 3) { return Month::MARCH;  }
  if (s == 4) { return Month::APRIL;  }
  if (s == 5) { return Month::MAY;  }
  if (s == 6) { return Month::JUNE;  }
  if (s == 7) { return Month::JULY;  }
  if (s == 8) { return Month::AUGUST; }
  if (s == 9) { return Month::SEPTEMBER;  }
  if (s == 10) { return Month::OCTOBER;  }  
  if (s == 11) { return Month::NOVEMBER;  }
  if (s == 12) { return Month::DECEMBER;  }  
}
#endif

bool RTC_adjust() {   //can be updated from GPS Date/Time infor
  if (fix.valid.date && fix.valid.time) {
#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
    RTCTime startTime(fix.dateTime.date, convertMonth(fix.dateTime.month), fix.dateTime.year+2000,
                   fix.dateTime.hours, fix.dateTime.minutes, fix.dateTime.seconds, DayOfWeek::FRIDAY, SaveLight::SAVING_TIME_ACTIVE );
// ToDo : 요일 처리
    RTC.setTime(startTime);
#elif defined(ARDUINO_ESP32_DEV)
    //ToDo : fix.dateTime.year is 2-digit, add +2000
    rtc.setTime(fix.dateTime.seconds, fix.dateTime.minutes, fix.dateTime.hours, fix.dateTime.date, fix.dateTime.month+1, fix.dateTime.year+2000);
#endif
    Serial.println("RTC Updated from GPS");
    return true;
  }
  return false;
}
