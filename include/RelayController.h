#pragma once
#include <Arduino.h>

class RelayController
{
private:
    byte _pin;
    bool _state;

public:
    RelayController(byte pin);
    void setup();
    void setState(bool state);
    void toggle();
    bool isOn() const;
};
