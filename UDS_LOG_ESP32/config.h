#ifndef CONFIG_H_
#define CONFIG_H_
/*************************************************************************************************/
/****         BUILD OPTION                                                                    ****/
/*************************************************************************************************/

/****         board selection                                                                 ****/
// #define UNOMINIMA
// #define ESP32S2
#define  VERSION        001

/****         Debugging with serial monitor and logging into SDCard                           ****/
#define DEBUG_SERIAL       // Comment out the line to disable serial debugging
#ifdef DEBUG_SERIAL
  #define DEBUG_PRINT(x) Serial.print(x)
  #define DEBUG_PRINTF(x,y) Serial.printf(x,y)
  #define DEBUG_PRINTLN(x) Serial.println(x)
  #define DEBUG_PRINTLN2(x,y) Serial.println(x,y)
  #define DEGUG_PRINT_VAR(x) Serial.print(#x ": "); Serial.println(x);
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTF(x,y)
  #define DEBUG_PRINTLN(x)
  #define DEBUG_PRINTLN2(x,y)
  #define DEGUG_PRINT_VAR(x)
#endif

#define LOG_SD       // Comment out the line to disable serial debugging

/****         GPS                                                                            ****/
// #define GPS_SERIAL 1
#define GPS_BAUD   9600 //57600
// #define I2C_GPS
// #define GPS_LED_INDICATOR

#endif /* CONFIG_H_ */
