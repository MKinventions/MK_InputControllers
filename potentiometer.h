#ifndef POTENTIOMETER_H
#define POTENTIOMETER_H

#include <Arduino.h>
#include "common.h"

class POTENTIOMETER {

public:

  POTENTIOMETER(uint8_t gpioPin);
  void begin();
  uint16_t readRaw();
  uint8_t readPotentiometer(direction_t direction, uint8_t value, uint16_t resolution);  

private:

  uint8_t _gpioPin;
};

#endif