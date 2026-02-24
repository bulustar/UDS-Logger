#include "Arduino.h"
#include "config.h"

#define ANALOG_IN_PIN  A0
#define REF_VOLTAGE    5.0
#define ADC_RESOLUTION 1024.0
#define R1             30000.0  // 30k, resistor values in voltage sensor (in ohms)
#define R2             10000.0  // 10k, resistor values in voltage sensor (in ohms)

float voltage_adc, voltage_in;
float minimal_voltage = 3.0;    // voltage threshold 3V


void power_init() {
  pinMode(ANALOG_IN_PIN, INPUT_PULLUP);  // set pull-up on analog pin 0
//  analogReference(AR_DEFAULT); // Default Analog Reference of 5.0V
  analogReadResolution(10); // Setting up for resolution of 10-Bits
}

float getVoltageT15() {
  int adc_value = analogRead(ANALOG_IN_PIN);
  voltage_adc = ((float)adc_value * REF_VOLTAGE) / ADC_RESOLUTION;
  voltage_in = voltage_adc * (R1 + R2) / R2;
//  DEGUG_PRINT_VAR(voltage_in);
  return voltage_in;
 }
 
void checkPower() {

  while (getVoltageT15() <= minimal_voltage){
    DEBUG_PRINTLN(F("T15 off - Going in Idle"));
    if (getVoltageT15() > minimal_voltage) break;
  //  LowPower.deepSleep(20000);   // Going into Low Power for 200 sec.
  // do something, OFF Pin: This pin is used to turn off the entire board's 5V power supply
    delay(1000);
  }
 }
