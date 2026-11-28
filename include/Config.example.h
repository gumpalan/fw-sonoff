#pragma once

// Wi-Fi Configuration
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"

// MQTT Configuration
#define MQTT_HOST IPAddress(192, 168, 1, 10)
#define MQTT_PORT 1883
#define MQTT_USER ""
#define MQTT_PASS ""
#define MQTT_DEVICE_NAME "sonoff-basic-r4-1"

// MQTT Topics
#define TOPIC_WILL "sonoff/basicr4-1/status"
#define TOPIC_RELAY_SET "sonoff/basicr4-1/relay/set"
#define TOPIC_RELAY_STATE "sonoff/basicr4-1/relay/state"

// Sonoff Basic R4 (ESP32-C3) GPIO Pinout
#define RELAY_PIN 4
#define LED_STATUS_PIN 6
#define BUTTON_PIN 9
#define MAGIC_SWITCH_PIN 5
#define THERMISTOR_PIN 3

// Timing Constants (ms)
#define BUTTON_DEBOUNCE_MS 50
#define WIFI_CHECK_INTERVAL_MS 5000
#define MQTT_CHECK_INTERVAL_MS 5000
