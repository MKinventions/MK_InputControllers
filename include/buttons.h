#ifndef BUTTONS_H
#define BUTTONS_H

#include <Arduino.h>

enum class ButtonEvent : uint8_t {
    NONE,
    SHORT_PRESS,
    LONG_PRESS,
    TOGGLE,
    MULTI_TAP
};

class BUTTON {
public:
    explicit BUTTON(uint8_t pin);

    void begin();
    void update();

    // Configuration
    void setDebounce(uint16_t ms);
    void setLongPressTime(uint32_t ms);
    void setMultiTap(uint8_t taps, uint32_t windowMs);
    void enableToggle(bool enable);

    // Event API
    ButtonEvent getEvent();
    bool toggleState() const;
    bool isPressed() const;

private:
    uint8_t _pin;

    // Config
    uint16_t _debounceMs;
    uint32_t _longPressMs;
    uint32_t _multiTapWindow;
    uint8_t  _multiTapCount;
    bool     _toggleEnabled;

    // State
    bool _currentState;
    bool _lastState;
    bool _toggleState;
    bool _longPressTriggered;

    unsigned long _debounceTime;
    unsigned long _pressTime;
    unsigned long _tapStart;

    uint8_t _tapCounter;

    ButtonEvent _event;
};

#endif
