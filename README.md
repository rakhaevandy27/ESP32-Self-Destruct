# ESP32 Boot-Limit Self-Destruct (`destroyer.h`)

A lightweight, dependency-free C++ header library for **ESP32** (PlatformIO / Arduino framework) that enforces a persistent boot counter in Non-Volatile Storage (NVS). Once the configured boot threshold is reached, it automatically erases the NVS partition (wiping stored credentials, tokens, and configuration) and places the microcontroller into an indefinite deep-sleep lockdown.

---

## Features

- **Zero External Dependencies:** Uses built-in ESP32 core libraries (`Preferences`, `nvs_flash`, `esp_sleep`).
- **Power-Loss Persistent:** Tracks boot counts in flash NVS rather than volatile RTC memory, surviving hard power cycles.
- **Automated Data Zeroization:** Calls `nvs_flash_erase()` upon reaching the boot limit and persists a lock flag so subsequent reboots remain locked.
- **Hardware Recovery Option:** Hold the configured reset pin (`GPIO 0` / `BOOT` by default) `LOW` for 3 seconds during startup to reset the counter and clear the lock state.
- **Manual Trigger API:** Call `destroyer.trigger()` from anywhere in your application to force an immediate wipe and lockdown.

---

## Project Structure

```text
├── include/
│   └── destroyer.h
├── src/
│   └── main.cpp
└── platformio.ini