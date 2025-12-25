#include "rotaryEncoder.h"

RotaryEncoder::RotaryEncoder(uint8_t pinA,
                             uint8_t pinB,
                             int32_t minValue,
                             int32_t maxValue)
: _pinA(pinA),
  _pinB(pinB),
  _lastA(false),
  _value(0),
  _min(minValue),
  _max(maxValue),
  _direction(ENCODER_NONE)
{}

void RotaryEncoder::begin() {
    pinMode(_pinA, INPUT_PULLUP);
    pinMode(_pinB, INPUT_PULLUP);
    _lastA = digitalRead(_pinA);
}

void RotaryEncoder::update() {
    bool A = digitalRead(_pinA);
    bool B = digitalRead(_pinB);

    _direction = ENCODER_NONE;

    if (A != _lastA) {
        if (B != A) {
            _direction = CLOCKWISE;
            if (_value < _max) _value++;
        } else {
            _direction = COUNTERCLOCKWISE;
            if (_value > _min) _value--;
        }
    }

    _lastA = A;
}

encoder_dir_t RotaryEncoder::getDirection() {
    return _direction;
}

int32_t RotaryEncoder::getRawValue() {
    return _value;
}

void RotaryEncoder::setRawValue(int32_t value) {
    if (value < _min) value = _min;
    if (value > _max) value = _max;
    _value = value;
}

uint16_t RotaryEncoder::getScaledValue(uint16_t outMin,
                                       uint16_t outMax,
                                       encoder_dir_t direction)
{
    if (_max == _min) return outMin;

    uint16_t scaled;

    if (direction == CLOCKWISE) {
        scaled = map(_value, _min, _max, outMin, outMax);
    } else {
        scaled = map(_value, _min, _max, outMax, outMin);
    }

    return constrain(scaled, outMin, outMax);
}
