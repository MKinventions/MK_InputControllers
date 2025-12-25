#include "buttons.h"

BUTTON::BUTTON(uint8_t pin)
: _pin(pin),
  _debounceMs(50),
  _longPressMs(1000),
  _multiTapWindow(400),
  _multiTapCount(2),
  _toggleEnabled(false),
  _currentState(false),
  _lastState(false),
  _toggleState(false),
  _longPressTriggered(false),
  _debounceTime(0),
  _pressTime(0),
  _tapStart(0),
  _tapCounter(0),
  _event(ButtonEvent::NONE)
{}

void BUTTON::begin() {
    pinMode(_pin, INPUT_PULLUP);
}

void BUTTON::setDebounce(uint16_t ms) {
    _debounceMs = ms;
}

void BUTTON::setLongPressTime(uint32_t ms) {
    _longPressMs = ms;
}

void BUTTON::setMultiTap(uint8_t taps, uint32_t windowMs) {
    _multiTapCount = taps;
    _multiTapWindow = windowMs;
}

void BUTTON::enableToggle(bool enable) {
    _toggleEnabled = enable;
}

void BUTTON::update() {
    bool reading = !digitalRead(_pin);
    _event = ButtonEvent::NONE;

    if (reading != _lastState) {
        _debounceTime = millis();
    }

    if (millis() - _debounceTime > _debounceMs) {
        if (reading != _currentState) {
            _currentState = reading;

            if (_currentState) {
                _pressTime = millis();
                _longPressTriggered = false;
            } else {
                if (!_longPressTriggered) {
                    _tapCounter++;
                    if (_tapCounter == 1) {
                        _tapStart = millis();
                    }

                    if (_toggleEnabled) {
                        _toggleState = !_toggleState;
                        _event = ButtonEvent::TOGGLE;
                    } else {
                        _event = ButtonEvent::SHORT_PRESS;
                    }
                }
            }
        }
    }

    if (_currentState && !_longPressTriggered &&
        millis() - _pressTime >= _longPressMs) {
        _longPressTriggered = true;
        _tapCounter = 0;
        _event = ButtonEvent::LONG_PRESS;
    }

    if (_tapCounter >= _multiTapCount &&
        millis() - _tapStart <= _multiTapWindow) {
        _tapCounter = 0;
        _event = ButtonEvent::MULTI_TAP;
    }

    if (_tapCounter > 0 &&
        millis() - _tapStart > _multiTapWindow) {
        _tapCounter = 0;
    }

    _lastState = reading;
}

ButtonEvent BUTTON::getEvent() {
    ButtonEvent ev = _event;
    _event = ButtonEvent::NONE;
    return ev;
}

bool BUTTON::toggleState() const {
    return _toggleState;
}

bool BUTTON::isPressed() const {
    return _currentState;
}
