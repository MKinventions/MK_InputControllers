#ifndef ROTARY_ENCODER_H
#define ROTARY_ENCODER_H
#include "common.h"


class RotaryEncoder {
public:
    RotaryEncoder(uint8_t pinA,
                  uint8_t pinB,
                  int32_t minValue = LONG_MIN,
                  int32_t maxValue = LONG_MAX);

    void begin();
    void update();

    /* Core getters */
    encoder_dir_t getDirection();
    int32_t getRawValue();
    void setRawValue(int32_t value);

    /* Scaled output (PWM / Servo / etc.) */
    uint16_t getScaledValue(uint16_t outMin,
                            uint16_t outMax,
                            encoder_dir_t direction = CLOCKWISE);

private:
    uint8_t _pinA;
    uint8_t _pinB;

    bool _lastA;
    int32_t _value;
    int32_t _min;
    int32_t _max;

    encoder_dir_t _direction;
};

#endif
