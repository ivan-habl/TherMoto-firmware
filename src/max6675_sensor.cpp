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
#define MAX6675_READ_INTERVAL 250

/*
 * Simple Kalman Filter Implementation
 * Ideal for smoothing 1D noisy data like temperature from MAX6675
 */
class SimpleKalmanFilter {
  private:
    float _err_measure;
    float _err_estimate;
    float _q;
    float _current_estimate;
    float _last_estimate;
    float _kalman_gain;

  public:
    SimpleKalmanFilter(float mea_e, float est_e, float q) {
        _err_measure = mea_e;
        _err_estimate = est_e;
        _q = q;
        _current_estimate = 0;
        _last_estimate = 0;
    }

    float updateEstimate(float mea) {
        _kalman_gain = _err_estimate / (_err_estimate + _err_measure);
        _current_estimate = _last_estimate + _kalman_gain * (mea - _last_estimate);
        _err_estimate = (1.0f - _kalman_gain) * _err_estimate + fabs(_last_estimate - _current_estimate) * _q;
        _last_estimate = _current_estimate;
        return _current_estimate;
    }

    void setEstimate(float est) {
        _current_estimate = est;
        _last_estimate = est;
    }
};

// mea_e: Measurement Uncertainty (Sensor Noise) - MAX6675 resolution is 0.25, noise maybe slightly higher
// est_e: Estimation Uncertainty (Initial)
// q: Process Noise (System Dynamics) - Lower = smoother but slower reaction
static SimpleKalmanFilter kf(0.5f, 0.5f, 0.05f);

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

    Serial.println("MAX6675 sensor initialized (Kalman Filter enabled)");
}

void loop_max6675() {
    // Limit reading frequency to allow sensor conversion (MAX6675 needs ~220ms)
    static unsigned long last_read_time = 0;
    if (millis() - last_read_time < MAX6675_READ_INTERVAL) {
        return;
    }
    last_read_time = millis();

    // Read the temperature from the thermocouple
    uint8_t status = thermocouple.read();

    if (status == STATUS_OK) {
        float raw_temp = thermocouple.getCelsius();

        // Kalman Filter Logic
        // Initialize filter on first valid reading to avoid starting from 0
        static bool first_reading = true;
        if (first_reading) {
            kf.setEstimate(raw_temp);
            first_reading = false;
        }

        // Apply Kalman Filter
        float filtered_temp = kf.updateEstimate(raw_temp);

        // Apply calibration offset
        float final_temp = filtered_temp + sensor_offset;

        // Reset error counter on successful read
        if (consecutive_errors > 0) {
            Serial.printf("✓ MAX6675 recovered after %lu errors\n", consecutive_errors);
            consecutive_errors = 0;
        }

        // Periodic success logging (every 1 second)
        if (get_var_stune_status() != 1 && Serial.availableForWrite() > 128) {
            if (millis() - last_success_log > 1000) {
                // Also show raw value for debugging
                Serial.printf("MAX6675: Temp %.2f°C (Raw: %.2f)\n", final_temp, raw_temp);
                last_success_log = millis();
            }
        }

        // Update the global variable
        set_var_temperature_ma6675(final_temp);
    } else {
        // Handle actual errors
        consecutive_errors++;

        // Immediately mark temperature as invalid to stop PID
        set_var_temperature_ma6675(-999.0f);

        // Log errors, but not too frequently
        if (consecutive_errors >= 10 && (millis() - last_error_log) > 5000) {
            Serial.printf("⚠️ MAX6675 Error: %lu consecutive failures (status=0x%02X)\n",
                          consecutive_errors, status);
            last_error_log = millis();
        }
    }
}
