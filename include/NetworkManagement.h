#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <functional>

enum ConnectionState
{
    NONE,
    DISCONNECTED,
    CONNECTING,
    CONNECTED
};

class NetworkManagement
{
private:
    WiFiClient _wifiClient;
    unsigned long _lastConnectionCheck = 0;

public:
    std::function<void(bool)> statusCallback;
    ConnectionState currentState;
    NetworkManagement();
    void setup();
    void loop();
    void reconnect();
    bool isConnected();
    WiFiClient &getClient();
};
