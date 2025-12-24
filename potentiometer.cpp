#include "potentiometer.h"


POTENTIOMETER ::POTENTIOMETER(uint8_t gpioPin) {

  _gpioPin = gpioPin;
}


void POTENTIOMETER ::begin() {
  pinMode(_gpioPin, INPUT);
}

uint16_t POTENTIOMETER ::readRaw() {
  return analogRead(_gpioPin);
}


uint8_t POTENTIOMETER ::readPotentiometer(direction_t direction, uint8_t value, uint16_t resolution) {
  uint16_t adcResolution;

  if (resolution == 1024) adcResolution = 1024;
  else if (resolution == 4095) adcResolution = 4095;
  else adcResolution = 1024;


  if (direction == CW && value == 180)
    return map(readRaw(), adcResolution, 0, 180, 0);
  else if (direction == CCW && value == 180)
    return map(readRaw(), adcResolution, 0, 0, 180);
  else if (direction == CW && value == 255)
    return map(readRaw(), adcResolution, 0, 255, 0);
  else if (direction == CCW && value == 255)
    return map(readRaw(), adcResolution, 0, 0, 255);
}
