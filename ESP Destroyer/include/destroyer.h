#pragma once

#include <Arduino.h>
#include <Preferences.h>
#include <nvs_flash.h>
#include <esp_sleep.h>

class Destroyer {
public:
    Destroyer(uint32_t maxBoots = 5, uint8_t resetPin = 0)
        : _maxBoots(maxBoots), _resetPin(resetPin) {}

    void begin() {
        pinMode(_resetPin, INPUT_PULLUP);

        if (digitalRead(_resetPin) == LOW) {
            uint32_t holdStart = millis();
            while (digitalRead(_resetPin) == LOW) {
                if (millis() - holdStart >= 3000) {
                    reset();
                    break;
                }
                delay(10);
            }
        }

        _prefs.begin(NVS_NAMESPACE, false);

        if (_prefs.getBool(LOCK_KEY, false)) {
            _prefs.end();
            lockdown();
        }

        uint32_t bootCount = _prefs.getUInt(BOOT_KEY, 0) + 1;
        _prefs.putUInt(BOOT_KEY, bootCount);
        _prefs.end();

        _currentBoot = bootCount;
        Serial.printf("[DESTROYER] Boot %u of %u\n", _currentBoot, _maxBoots);

        if (_currentBoot >= _maxBoots) {
            trigger();
        }
    }

    void reset() {
        _prefs.begin(NVS_NAMESPACE, false);
        _prefs.putUInt(BOOT_KEY, 0);
        _prefs.putBool(LOCK_KEY, false);
        _prefs.end();

        Serial.println("[DESTROYER] Counter reset to 0.");
    }

    void trigger() {
        Serial.println("[DESTROYER] Limit reached. Wiping NVS and locking down...");
        Serial.flush();

        nvs_flash_erase();
        nvs_flash_init();

        _prefs.begin(NVS_NAMESPACE, false);
        _prefs.putBool(LOCK_KEY, true);
        _prefs.end();

        lockdown();
    }

    uint32_t getBootCount() const { return _currentBoot; }
    bool isFinalBoot() const { return _currentBoot == (_maxBoots - 1); }

private:
    static constexpr char NVS_NAMESPACE[] = "sys_sec";
    static constexpr char BOOT_KEY[]      = "boot_cnt";
    static constexpr char LOCK_KEY[]      = "locked";

    uint32_t _maxBoots;
    uint8_t  _resetPin;
    uint32_t _currentBoot = 0;
    Preferences _prefs;

    [[noreturn]] void lockdown() {
        Serial.println("[DESTROYER] Device locked. Entering permanent deep sleep.");
        Serial.flush();
        esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
        esp_deep_sleep_start();
    }
};