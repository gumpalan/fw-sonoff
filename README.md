# fw-sonoff

Firmware ESP32-C3 minimalis untuk **Sonoff Basic R4** berbasis PlatformIO dan framework Arduino, terintegrasi dengan layanan `svc-iot` melalui protokol MQTT.

---

## Fitur

| Fitur | Keterangan |
|---|---|
| **Wi-Fi & MQTT Non-Blocking** | Koneksi Wi-Fi non-blocking dan MQTT asinkron (`AsyncMqttClient`) |
| **Last Will & Testament** | Publikasi status koneksi otomatis (`online` / `offline`) |
| **Tombol Fisik** | Toggle relay dengan debounce |
| **LED Status** | Indikator visual status Wi-Fi, MQTT, dan kondisi relay |
| **Arsitektur OOP Modular** | `DeviceIoT`, `NetworkManagement`, `MQTTManagement`, `RelayController`, `ButtonHandler` |

---

## Hardware & Pinout (Sonoff Basic R4)

| GPIO | Fungsi | Keterangan |
|---|---|---|
| `GPIO 4` | Relay | Active HIGH |
| `GPIO 6` | Blue LED | Indikator status (Active HIGH) |
| `GPIO 9` | Push Button | Active LOW (`INPUT_PULLUP`), sekaligus pin BOOT untuk flashing |
| `GPIO 5` | Magic Switch | Input deteksi zero-cross (cadangan) |
| `GPIO 3` | Thermistor | Input ADC NTC internal (cadangan) |

> [!WARNING]
> Sonoff Basic R4 menggunakan catu daya non-isolated. **Jangan pernah** menghubungkan adaptor USB-to-UART atau programmer eksternal saat perangkat terhubung ke listrik AC PLN.

---

## MQTT Topics

Device ID default: `sonoff-basic-r4-1` (dapat disesuaikan di `include/Config.h`).

| Topik | Arah | Payload |
|---|---|---|
| `sonoff/basicr4-1/status` | Publish (Retained) | `online` / `offline` |
| `sonoff/basicr4-1/relay/set` | Subscribe | `ON`, `1`, `true`, `OFF`, `0`, `false`, `TOGGLE` |
| `sonoff/basicr4-1/relay/state` | Publish (Retained) | `ON` / `OFF` |

---

## LED Status

- **Kedip cepat (250 ms):** Menghubungkan ke Wi-Fi.
- **Kedip lambat (1000 ms):** Wi-Fi terhubung, menghubungkan ke broker MQTT.
- **Menyala / mati stabil:** Terhubung ke Wi-Fi dan MQTT; mengikuti status relay.

---

## Konfigurasi

Salin berkas template konfigurasi menjadi `include/Config.h` (diabaikan oleh Git):

```bash
cp include/Config.example.h include/Config.h
```

Sesuaikan nilai `WIFI_SSID`, `WIFI_PASS`, `MQTT_HOST`, `MQTT_PORT`, `MQTT_USER`, `MQTT_PASS`, serta topik MQTT pada `include/Config.h`.

---

## Registrasi Device (`devices.yaml`)

Tambahkan definisi berikut ke `config/devices.yaml` pada layanan `svc-iot`:

```yaml
- id: "sonoff-basic-r4-1"
  name: "Sonoff Basic R4"
  driver: "custom"
  channels:
    - id: "relay"
      name: "Relay"
      direction: "bidirectional"
      command_topic: "sonoff/basicr4-1/relay/set"
      state_topic: "sonoff/basicr4-1/relay/state"
      type: "boolean"
      ui_hint: "toggle"
```

---

## Build & Upload

### Prasyarat

- [PlatformIO](https://platformio.org/) (CLI atau ekstensi VS Code)
- Adaptor USB-to-UART (level logika 3.3V)

### Langkah Flashing

1. Pastikan Sonoff Basic R4 **terputus** dari listrik AC.
2. Hubungkan `3.3V`, `GND`, `TX` → `RX`, dan `RX` → `TX` ke adaptor USB-to-UART.
3. Tekan dan tahan tombol onboard (`GPIO 9`) saat menyalakan daya untuk masuk ke mode bootloader.
4. Kompilasi dan upload firmware:

```bash
pio run              # Kompilasi
pio run -t upload    # Upload ke ESP32-C3
pio device monitor   # Serial monitor (115200 baud)
```

> [!NOTE]
> Banyak adaptor USB-to-UART tidak mampu memasok arus 3.3V yang cukup saat inisialisasi Wi-Fi ESP32-C3 (puncak ~300–400 mA), yang dapat menyebabkan boot loop `rst:0x1 (POWERON)` saat pengujian di meja. Gunakan regulator 3.3V eksternal (≥500 mA) atau uji langsung menggunakan catu daya AC setelah seluruh kabel serial dilepas.
