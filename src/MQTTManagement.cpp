#include "MQTTManagement.h"

MQTTManagement::MQTTManagement(NetworkManagement &connection)
    : _connection(connection),
      _mqttClient(),
      messageReceivedCallback(nullptr),
      statusCallback(nullptr)
{
    _clientId = String(MQTT_DEVICE_NAME) + "-" + String((uint32_t)ESP.getEfuseMac(), HEX);
}

void MQTTManagement::setup()
{
    _mqttClient.onConnect([this](bool sessionPresent)
                          { this->_onMqttConnect(sessionPresent); });

    _mqttClient.onDisconnect([this](AsyncMqttClientDisconnectReason reason)
                             { this->_onMqttDisconnect(reason); });

    _mqttClient.onMessage([this](char *topic, char *payload, AsyncMqttClientMessageProperties properties, size_t len, size_t index, size_t total)
                          { this->_onMqttMessage(topic, payload, properties, len, index, total); });

    _mqttClient.setClientId(_clientId.c_str());
    _mqttClient.setServer(_host, _port);
    _mqttClient.setCredentials(_username, _password);
    _mqttClient.setWill(_willTopic, 1, true, "offline");
}

void MQTTManagement::loop()
{
    unsigned long now = millis();
    if (now - _lastConnectionCheck < MQTT_CHECK_INTERVAL_MS)
    {
        return;
    }
    _lastConnectionCheck = now;

    if (!_mqttClient.connected())
    {
        reconnect();
    }
}

void MQTTManagement::reconnect()
{
    if (!_connection.isConnected())
    {
        return;
    }

    if (!_mqttClient.connected())
    {
        _mqttClient.connect();
    }
}

bool MQTTManagement::isConnected()
{
    return _mqttClient.connected();
}

bool MQTTManagement::publish(const char *topic, const char *payload, bool retain)
{
    if (!_mqttClient.connected())
    {
        return false;
    }
    return _mqttClient.publish(topic, 1, retain, payload) > 0;
}

bool MQTTManagement::subscribe(const char *topic)
{
    if (!_mqttClient.connected())
    {
        return false;
    }
    return _mqttClient.subscribe(topic, 1) > 0;
}

void MQTTManagement::_onMqttConnect(bool sessionPresent)
{
    publish(_willTopic, "online", true);
    for (const String &topic : _topicsToSubscribe)
    {
        subscribe(topic.c_str());
    }
    if (statusCallback)
    {
        statusCallback(true);
    }
}

void MQTTManagement::_onMqttDisconnect(AsyncMqttClientDisconnectReason reason)
{
    if (statusCallback)
    {
        statusCallback(false);
    }
}

void MQTTManagement::_onMqttMessage(char *topic, char *payload, AsyncMqttClientMessageProperties properties, size_t len, size_t index, size_t total)
{
    String message;
    message.reserve(len);
    for (size_t i = 0; i < len; i++)
    {
        message += payload[i];
    }

    if (messageReceivedCallback)
    {
        messageReceivedCallback(String(topic), message);
    }
}
