#include "max6675_sensor.h"
#include "max6675.h"
#include "setup.h"
#include "vars.h"
#include <Arduino.h>
#include <Preferences.h>

MAX6675 thermocouple(PIN_MAX6675_CS, PIN_MAX6675_SO, PIN_MAX6675_SCK);

// Error tracking
static uint32_t consecutive_errors = 0;
static unsigned long last_error_log = 0;
static unsigned long last_success_log = 0;

// Filter and Timing settings
#define MAX6675_READ_INTERVAL 350

// Window size 5 = ~1.75 seconds of history (at MAX6675_READ_INTERVAL 350 rate).
// This provides better smoothing for noisy MAX6675.
#define FILTER_WINDOW_SIZE 5

static float temp_history[FILTER_WINDOW_SIZE] = {0};
static uint8_t history_index = 0;
static bool history_filled = false;

// Temperature offset for calibration (°C)
static float sensor_offset = 0.0f;
static Preferences prefs;

// Load sensor offset from NVS
static void load_sensor_offset() {
    prefs.begin("sensor", true); // read-only
    sensor_offset = prefs.getFloat("offset", 0.0f);
    prefs.end();

    if (sensor_offset != 0.0f) {
        Serial.printf("✓ MAX6675 calibration offset loaded: %.2f°C\n", sensor_offset);
    }
}

// Save sensor offset to NVS
void save_sensor_offset(float offset) {
    sensor_offset = offset;
    if (!prefs.begin("sensor", false)) {
        Serial.println("⚠️ Failed to open Preferences for sensor offset save");
        return;
    }
    prefs.putFloat("offset", offset);
    prefs.end();
    Serial.printf("✓ MAX6675 calibration offset saved: %.2f°C\n", offset);
}

// Get current sensor offset
float get_sensor_offset() {
    return sensor_offset;
}

// Helper for median filter
static float get_median_temp() {
    float sorted[FILTER_WINDOW_SIZE];
    uint8_t count = history_filled ? FILTER_WINDOW_SIZE : history_index;

    if (count == 0)
        return 0.0f; // Should not happen if called after insertion

    // Copy valid history to temp array
    // Note: temp_history is circular, but for median we just need the values, order doesn't matter
    if (history_filled) {
        memcpy(sorted, temp_history, sizeof(temp_history));
    } else {
        memcpy(sorted, temp_history, count * sizeof(float));
    }

    // Bubble sort
    for (uint8_t i = 0; i < count - 1; i++) {
        for (uint8_t j = 0; j < count - i - 1; j++) {
            if (sorted[j] > sorted[j + 1]) {
                float temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    // Return middle element
    return sorted[count / 2];
}

void setup_max6675() {
    // We can add a small delay to allow the sensor to stabilize.
    delay(500);
    thermocouple.begin();

    // Load calibration offset from NVS
    load_sensor_offset();

    Serial.println("MAX6675 sensor initialized");
}

void loop_max6675() {
    // Limit reading frequency to allow sensor conversion (MAX6675 needs ~220ms, user requested 500ms)
    static unsigned long last_read_time = 0;
    if (millis() - last_read_time < MAX6675_READ_INTERVAL) {
        return;
    }
    last_read_time = millis();

    // Read the temperature from the thermocouple
    uint8_t status = thermocouple.read();

    if (status == STATUS_OK) {
        float raw_temp = thermocouple.getCelsius();

        // Add to history
        temp_history[history_index] = raw_temp;
        history_index = (history_index + 1) % FILTER_WINDOW_SIZE;
        if (history_index == 0)
            history_filled = true;

        // Apply calibration offset to the MEDIAN filtered value
        float temp = get_median_temp() + sensor_offset;

        // Reset error counter on successful read
        if (consecutive_errors > 0) {
            Serial.printf("✓ MAX6675 recovered after %lu errors\n", consecutive_errors);
            consecutive_errors = 0;
        }

        // Periodic success logging (every 1 second)
        // Disable logging if sTune is running (status == 1) to avoid polluting the serial output
        // Check buffer space to avoid blocking if Serial is not connected/read
        if (get_var_stune_status() != 1 && Serial.availableForWrite() > 128) {
            if (millis() - last_success_log > 1000) {
                // Also show raw value for debugging if needed, but let's keep it clean
                Serial.printf("MAX6675: Temp %.2f°C (Raw: %.2f)\n", temp, raw_temp);
                last_success_log = millis();
            }
        }

        // Update the global variable only on success
        set_var_temperature_ma6675(temp);
    } else {
        // Handle actual errors (ignore WAIT/busy status if it existed, but here we treat non-OK as error)
        consecutive_errors++;

        // Immediately mark temperature as invalid to stop PID
        set_var_temperature_ma6675(-999.0f);

        // Log errors, but not too frequently
        // Start logging after 10 consecutive errors, then every 5 seconds
        if (consecutive_errors >= 10 && (millis() - last_error_log) > 5000) {
            Serial.printf("⚠️ MAX6675 Error: %lu consecutive failures (status=0x%02X)\n",
                          consecutive_errors, status);
            last_error_log = millis();
        }
    }
}
