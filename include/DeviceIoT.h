#pragma once
#include <Arduino.h>
#include "NetworkManagement.h"
#include "MQTTManagement.h"
#include "RelayController.h"
#include "ButtonHandler.h"

class DeviceIoT
{
private:
    NetworkManagement _networkManagement;
    MQTTManagement _mqttManagement;
    RelayController _relay;
    ButtonHandler _button;
    unsigned long _lastLedBlink = 0;
    bool _ledState = false;
    void _wifiStatusHandle(bool connected);
    void _mqttStatusHandle(bool connected);
    void _mqttMessageHandle(String topic, String payload);
    void _buttonPressedHandle();
    void _statusLedHandle();
    void _publishRelayState();

public:
    DeviceIoT();
    void setup();
    void loop();
};
