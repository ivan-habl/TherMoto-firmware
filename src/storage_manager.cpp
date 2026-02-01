#include "storage_manager.h"
#include "vars.h"
#include <Arduino.h>
#include <LittleFS.h>
#include <Preferences.h>

Preferences preferences;

// Variables for delayed save
static int32_t last_saved_setpoint = 0;
static int32_t prev_loop_setpoint = 0;
static uint32_t last_change_time = 0;
static bool pending_save = false;
const uint32_t SAVE_DELAY_MS = 5000;

void storage_init() {
    // Инициализация LittleFS для ассетов
    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS Mount Failed");
    } else {
        Serial.println("LittleFS Mounted");
    }

    Serial.println("Storage: Using Preferences (NVS)");
}

void storage_save() {
    // Открываем namespace "settings" в режиме R/W (false)
    if (preferences.begin("settings", false)) {
        int32_t setpoint = get_var_setpoint_temperature();

        preferences.putInt("setpoint", setpoint);
        preferences.putFloat("kp", get_var_pid_kp());
        preferences.putFloat("ki", get_var_pid_ki());
        preferences.putFloat("kd", get_var_pid_kd());
        preferences.end();
        Serial.println("Settings saved to NVS");

        // Update tracking variables
        last_saved_setpoint = setpoint;
        pending_save = false;
    } else {
        Serial.println("Failed to open Preferences for saving");
    }
}

void storage_load() {
    // Открываем namespace "settings" в режиме Read-Only (true)
    if (preferences.begin("settings", true)) {
        // Читаем значения. Если ключа нет, используется текущее значение переменной (default)
        int32_t setpoint = preferences.getInt("setpoint", get_var_setpoint_temperature());
        float kp = preferences.getFloat("kp", get_var_pid_kp());
        float ki = preferences.getFloat("ki", get_var_pid_ki());
        float kd = preferences.getFloat("kd", get_var_pid_kd());

        set_var_setpoint_temperature(setpoint);
        set_var_pid_kp(kp);
        set_var_pid_ki(ki);
        set_var_pid_kd(kd);

        // Sync tracking variables
        last_saved_setpoint = setpoint;
        prev_loop_setpoint = setpoint;

        preferences.end();
        Serial.printf("Settings loaded: Setpoint=%d, Kp=%.2f, Ki=%.2f, Kd=%.2f\n",
                      (int)setpoint, kp, ki, kd);
    } else {
        Serial.println("No settings found in NVS (using defaults)");
        // Sync tracking variables with defaults
        last_saved_setpoint = get_var_setpoint_temperature();
        prev_loop_setpoint = last_saved_setpoint;
    }
}

void storage_tick() {
    int32_t current_setpoint = get_var_setpoint_temperature();

    // Check if value changed since last loop iteration
    if (current_setpoint != prev_loop_setpoint) {
        last_change_time = millis();
        pending_save = true;
        prev_loop_setpoint = current_setpoint;
    }

    // Check if we need to save
    if (pending_save && (millis() - last_change_time > SAVE_DELAY_MS)) {
        // Only save if it's actually different from what's in NVS
        if (current_setpoint != last_saved_setpoint) {
            storage_save();
        } else {
            pending_save = false; // Value returned to original, no need to save
        }
    }
}
