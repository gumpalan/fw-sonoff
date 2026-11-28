#include "RelayController.h"

RelayController::RelayController(byte pin)
    : _pin(pin),
      _state(false)
{
}

void RelayController::setup()
{
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, LOW);
    _state = false;
}

void RelayController::setState(bool state)
{
    _state = state;
    digitalWrite(_pin, _state ? HIGH : LOW);
}

void RelayController::toggle()
{
    setState(!_state);
}

bool RelayController::isOn() const
{
    return _state;
}
