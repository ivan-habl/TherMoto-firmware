#include "storage_manager.h"
#include "vars.h"
#include <Arduino.h>
#include <LittleFS.h>
#include <Preferences.h>
#include <math.h>

Preferences preferences;

// Variables for delayed save
static int32_t last_saved_setpoint = 0;
static int32_t prev_loop_setpoint = 0;

static float last_saved_kp = 0.0f;
static float prev_loop_kp = 0.0f;
static float last_saved_ki = 0.0f;
static float prev_loop_ki = 0.0f;
static float last_saved_kd = 0.0f;
static float prev_loop_kd = 0.0f;

static uint32_t last_change_time = 0;
static bool pending_save = false;
const uint32_t SAVE_DELAY_MS = 5000;

void storage_init() {
    // Инициализация LittleFS для ассетов
    if (!LittleFS.begin(false)) {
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
        float kp = get_var_pid_kp();
        float ki = get_var_pid_ki();
        float kd = get_var_pid_kd();

        preferences.putInt("setpoint", setpoint);
        preferences.putFloat("kp", kp);
        preferences.putFloat("ki", ki);
        preferences.putFloat("kd", kd);
        preferences.end();
        Serial.println("Settings saved to NVS");

        // Update tracking variables
        last_saved_setpoint = setpoint;
        last_saved_kp = kp;
        last_saved_ki = ki;
        last_saved_kd = kd;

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

        last_saved_kp = kp;
        prev_loop_kp = kp;

        last_saved_ki = ki;
        prev_loop_ki = ki;

        last_saved_kd = kd;
        prev_loop_kd = kd;

        preferences.end();
        Serial.printf("Settings loaded: Setpoint=%d, Kp=%.2f, Ki=%.2f, Kd=%.2f\n",
                      (int)setpoint, kp, ki, kd);
    } else {
        Serial.println("No settings found in NVS (using defaults)");
        // Sync tracking variables with defaults
        last_saved_setpoint = get_var_setpoint_temperature();
        prev_loop_setpoint = last_saved_setpoint;

        last_saved_kp = get_var_pid_kp();
        prev_loop_kp = last_saved_kp;

        last_saved_ki = get_var_pid_ki();
        prev_loop_ki = last_saved_ki;

        last_saved_kd = get_var_pid_kd();
        prev_loop_kd = last_saved_kd;
    }
}

void storage_tick() {
    // Вызывать только раз в 100ms
    static unsigned long last_check = 0;
    if (millis() - last_check < 100)
        return;
    last_check = millis();

    int32_t current_setpoint = get_var_setpoint_temperature();
    float current_kp = get_var_pid_kp();
    float current_ki = get_var_pid_ki();
    float current_kd = get_var_pid_kd();

    bool changed = false;

    // Check if value changed since last loop iteration
    if (current_setpoint != prev_loop_setpoint) {
        prev_loop_setpoint = current_setpoint;
        changed = true;
    }
    if (fabsf(current_kp - prev_loop_kp) > 0.0001f) {
        prev_loop_kp = current_kp;
        changed = true;
    }
    if (fabsf(current_ki - prev_loop_ki) > 0.0001f) {
        prev_loop_ki = current_ki;
        changed = true;
    }
    if (fabsf(current_kd - prev_loop_kd) > 0.0001f) {
        prev_loop_kd = current_kd;
        changed = true;
    }

    if (changed) {
        last_change_time = millis();
        pending_save = true;
    }

    // Check if we need to save
    if (pending_save && (millis() - last_change_time > SAVE_DELAY_MS)) {
        // Only save if it's actually different from what's in NVS
        bool needs_save = false;

        if (current_setpoint != last_saved_setpoint)
            needs_save = true;
        if (fabsf(current_kp - last_saved_kp) > 0.0001f)
            needs_save = true;
        if (fabsf(current_ki - last_saved_ki) > 0.0001f)
            needs_save = true;
        if (fabsf(current_kd - last_saved_kd) > 0.0001f)
            needs_save = true;

        if (needs_save) {
            storage_save();
        } else {
            pending_save = false; // Value returned to original, no need to save
        }
    }
}
