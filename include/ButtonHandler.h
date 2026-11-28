#pragma once
#include <Arduino.h>
#include <functional>

class ButtonHandler
{
private:
    byte _pin;
    unsigned long _debounceMs;
    unsigned long _lastPressTime;
    bool _lastRawState;
    bool _stableState;

public:
    std::function<void()> onPressedCallback;
    ButtonHandler(byte pin, unsigned long debounceMs = 200);
    void setup();
    void loop();
};
