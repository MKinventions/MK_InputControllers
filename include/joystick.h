#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <Arduino.h>
#include "common.h"


class JOYSTICK {

public:

  JOYSTICK(uint8_t gpioPin);
  void begin(); 
  uint16_t readRaw();
  uint8_t readJoystick(direction_t direction, uint8_t value, uint16_t resolution);  

private:

  uint8_t _gpioPin;
};

#endif