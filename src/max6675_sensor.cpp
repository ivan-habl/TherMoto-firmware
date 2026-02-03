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

void setup_max6675() {
    // We can add a small delay to allow the sensor to stabilize.
    delay(500);
    thermocouple.begin();

    // Load calibration offset from NVS
    load_sensor_offset();

    Serial.println("MAX6675 sensor initialized");
}

void loop_max6675() {
    // Limit reading frequency to allow sensor conversion (MAX6675 needs ~220ms)
    static unsigned long last_read_time = 0;
    if (millis() - last_read_time < 250) {
        return;
    }
    last_read_time = millis();

    // Read the temperature from the thermocouple
    uint8_t status = thermocouple.read();

    if (status == STATUS_OK) {
        // Apply calibration offset
        float temp = thermocouple.getCelsius() + sensor_offset;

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
                Serial.printf("MAX6675: Temperature %.2f°C\n", temp);
                last_success_log = millis();
            }
        }

        // Update the global variable only on success
        set_var_temperature_ma6675(temp);
    } else {
        // Handle actual errors (ignore WAIT/busy status if it existed, but here we treat non-OK as error)
        consecutive_errors++;

        // Log errors, but not too frequently
        // Start logging after 10 consecutive errors, then every 5 seconds
        if (consecutive_errors >= 10 && (millis() - last_error_log) > 5000) {
            Serial.printf("⚠️ MAX6675 Error: %lu consecutive failures (status=0x%02X)\n",
                          consecutive_errors, status);
            last_error_log = millis();

            // Update UI with error value only after persistent failure
            set_var_temperature_ma6675(-999.0);
        }
    }
}