#include "DeviceIoT.h"
#include "Config.h"

DeviceIoT::DeviceIoT()
    : _networkManagement(),
      _mqttManagement(_networkManagement),
      _relay(RELAY_PIN),
      _button(BUTTON_PIN, BUTTON_DEBOUNCE_MS)
{
    _networkManagement.statusCallback = [this](bool status)
    {
        this->_wifiStatusHandle(status);
    };

    _mqttManagement.statusCallback = [this](bool status)
    {
        this->_mqttStatusHandle(status);
    };

    _mqttManagement.messageReceivedCallback = [this](String topic, String payload)
    {
        this->_mqttMessageHandle(topic, payload);
    };

    _button.onPressedCallback = [this]()
    {
        this->_buttonPressedHandle();
    };
}

void DeviceIoT::setup()
{
    Serial.println("[DeviceIoT] Booting Sonoff Basic R4...");
    pinMode(LED_STATUS_PIN, OUTPUT);
    digitalWrite(LED_STATUS_PIN, LOW);

    _relay.setup();
    _button.setup();
    _networkManagement.setup();
    _mqttManagement.setup();
    Serial.println("[DeviceIoT] Setup complete.");
}

void DeviceIoT::loop()
{
    _networkManagement.loop();
    _mqttManagement.loop();
    _button.loop();
    _statusLedHandle();
}

void DeviceIoT::_wifiStatusHandle(bool connected)
{
    if (connected)
    {
        _mqttManagement.reconnect();
    }
}

void DeviceIoT::_mqttStatusHandle(bool connected)
{
    if (connected)
    {
        _publishRelayState();
    }
}

void DeviceIoT::_mqttMessageHandle(String topic, String payload)
{
    Serial.printf("[MQTT] %s -> %s\n", topic.c_str(), payload.c_str());
    if (topic == TOPIC_RELAY_SET)
    {
        payload.trim();
        payload.toUpperCase();
        if (payload == "ON" || payload == "1" || payload == "TRUE")
        {
            _relay.setState(true);
            _publishRelayState();
        }
        else if (payload == "OFF" || payload == "0" || payload == "FALSE")
        {
            _relay.setState(false);
            _publishRelayState();
        }
        else if (payload == "TOGGLE")
        {
            _relay.toggle();
            _publishRelayState();
        }
    }
}

void DeviceIoT::_buttonPressedHandle()
{
    Serial.println("[Button] Physical button pressed");
    _relay.toggle();
    _publishRelayState();
}

void DeviceIoT::_publishRelayState()
{
    _mqttManagement.publish(TOPIC_RELAY_STATE, _relay.isOn() ? "ON" : "OFF", true);
}

void DeviceIoT::_statusLedHandle()
{
    unsigned long now = millis();

    if (!_networkManagement.isConnected())
    {
        if (now - _lastLedBlink >= 250)
        {
            _lastLedBlink = now;
            _ledState = !_ledState;
            digitalWrite(LED_STATUS_PIN, _ledState ? HIGH : LOW);
        }
    }
    else if (!_mqttManagement.isConnected())
    {
        if (now - _lastLedBlink >= 1000)
        {
            _lastLedBlink = now;
            _ledState = !_ledState;
            digitalWrite(LED_STATUS_PIN, _ledState ? HIGH : LOW);
        }
    }
    else
    {
        digitalWrite(LED_STATUS_PIN, _relay.isOn() ? HIGH : LOW);
    }
}
