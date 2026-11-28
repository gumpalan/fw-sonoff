# fw-sonoff

Minimalist custom ESP32-C3 firmware for **Sonoff Basic R4** built with PlatformIO and Arduino framework.

## Features

- Non-blocking Wi-Fi and async MQTT client (`AsyncMqttClient`)
- MQTT Last Will and Testament (`online` / `offline`)
- Physical push-button toggle with debounce
- Status LED indicator for Wi-Fi, MQTT, and relay state
- Modular OOP architecture (`DeviceIoT`, `NetworkManagement`, `MQTTManagement`, `RelayController`, `ButtonHandler`)

## Hardware Pinout (Sonoff Basic R4)

| GPIO | Function | Notes |
| :--- | :--- | :--- |
| `GPIO 4` | Relay | Active HIGH |
| `GPIO 6` | Blue LED | Status indicator (Active HIGH) |
| `GPIO 9` | Push Button | Active LOW (`INPUT_PULLUP`), also used as BOOT pin for flashing |
| `GPIO 5` | Magic Switch | Zero-cross detection input (reserved) |
| `GPIO 3` | Thermistor | Internal NTC ADC input (reserved) |

> **Warning:** Sonoff Basic R4 uses a non-isolated power supply. **Never** connect a USB-to-UART adapter or any external programmer while the device is connected to AC mains.

## Installation

### 1. Prerequisites

- [PlatformIO](https://platformio.org/) (CLI or VS Code extension)
- USB-to-UART adapter (3.3V logic)

### 2. Configure Credentials

Copy the example configuration file and edit it with your Wi-Fi and MQTT broker settings:

```bash
cp include/Config.example.h include/Config.h
```

Update `WIFI_SSID`, `WIFI_PASS`, `MQTT_HOST`, `MQTT_PORT`, `MQTT_USER`, `MQTT_PASS`, and topic definitions in `include/Config.h`. (`include/Config.h` is ignored by Git.)

### 3. Build & Flash

1. Disconnect the Sonoff Basic R4 from AC mains.
2. Connect `3.3V`, `GND`, `TX` -> `RX`, and `RX` -> `TX` to the USB-to-UART adapter.
3. Hold the onboard button (`GPIO 9`) while powering on to enter bootloader mode.
4. Build and upload:

```bash
pio run -t upload
```

> **Note:** Many USB-to-UART adapters cannot supply enough 3.3V current for ESP32-C3 Wi-Fi initialization (~300–400 mA peak), which can cause `rst:0x1 (POWERON)` boot loops during bench testing. Use an external 3.3V regulator (≥500 mA) or test on AC mains after disconnecting all serial wires.

## MQTT Topics

Default topics (configurable in `include/Config.h`):

| Topic | Direction | Payload |
| :--- | :--- | :--- |
| `sonoff/basicr4-1/status` | Publish (Retained) | `online` / `offline` |
| `sonoff/basicr4-1/relay/set` | Subscribe | `ON`, `1`, `true`, `OFF`, `0`, `false`, `TOGGLE` |
| `sonoff/basicr4-1/relay/state` | Publish (Retained) | `ON` / `OFF` |

## LED Status

- **Fast blink (250 ms):** Connecting to Wi-Fi
- **Slow blink (1000 ms):** Wi-Fi connected, connecting to MQTT broker
- **Solid ON / OFF:** Connected to Wi-Fi and MQTT; mirrors relay state
