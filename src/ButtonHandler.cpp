#include "ButtonHandler.h"

ButtonHandler::ButtonHandler(byte pin, unsigned long debounceMs)
    : _pin(pin),
      _debounceMs(debounceMs),
      _lastPressTime(0),
      _lastRawState(HIGH),
      _stableState(HIGH),
      onPressedCallback(nullptr)
{
}

void ButtonHandler::setup()
{
    pinMode(_pin, INPUT_PULLUP);
    _lastRawState = digitalRead(_pin);
    _stableState = _lastRawState;
}

void ButtonHandler::loop()
{
    bool currentRaw = digitalRead(_pin);
    unsigned long now = millis();

    if (currentRaw != _lastRawState)
    {
        _lastPressTime = now;
        _lastRawState = currentRaw;
    }

    if ((now - _lastPressTime) >= _debounceMs && currentRaw != _stableState)
    {
        _stableState = currentRaw;
        if (_stableState == LOW && onPressedCallback)
        {
            onPressedCallback();
        }
    }
}
