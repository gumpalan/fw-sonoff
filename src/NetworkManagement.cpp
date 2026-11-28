#include "NetworkManagement.h"
#include "Config.h"

NetworkManagement::NetworkManagement()
    : _wifiClient(),
      statusCallback(nullptr),
      currentState(NONE)
{
}

void NetworkManagement::setup()
{
    Serial.println("[Network] Starting WiFi...");
    Serial.flush();
    WiFi.mode(WIFI_STA);
    WiFi.setTxPower(WIFI_POWER_8_5dBm);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    currentState = CONNECTING;
}

void NetworkManagement::loop()
{
    unsigned long now = millis();
    if (now - _lastConnectionCheck < WIFI_CHECK_INTERVAL_MS)
    {
        return;
    }
    _lastConnectionCheck = now;

    if (isConnected())
    {
        if (currentState != CONNECTED)
        {
            currentState = CONNECTED;
            if (statusCallback)
            {
                statusCallback(true);
            }
        }
    }
    else
    {
        if (currentState == CONNECTED)
        {
            currentState = DISCONNECTED;
            if (statusCallback)
            {
                statusCallback(false);
            }
        }
        else if (currentState != CONNECTING)
        {
            currentState = CONNECTING;
            reconnect();
        }
    }
}

void NetworkManagement::reconnect()
{
    if (!WiFi.reconnect())
    {
        currentState = DISCONNECTED;
    }
}

bool NetworkManagement::isConnected()
{
    return WiFi.status() == WL_CONNECTED;
}

WiFiClient &NetworkManagement::getClient()
{
    return _wifiClient;
}
