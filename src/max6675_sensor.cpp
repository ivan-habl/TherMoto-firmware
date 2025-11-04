#include "max6675_sensor.h"
#include "max6675.h"
#include "vars.h"
#include <Arduino.h>

// GPIOs for software SPI
#define SCK_PIN 5
#define CS_PIN 4
#define SO_PIN 0

MAX6675 thermocouple(CS_PIN, SO_PIN, SCK_PIN);

// Error tracking
static uint32_t consecutive_errors = 0;
static unsigned long last_error_log = 0;
static unsigned long last_success_log = 0;

void setup_max6675() {
    // We can add a small delay to allow the sensor to stabilize.
    delay(500);
    thermocouple.begin();
    Serial.println("MAX6675 sensor initialized");
}

void loop_max6675() {
    // Read the temperature from the thermocouple
    uint8_t status = thermocouple.read();
    float temp;

    if (status == STATUS_OK) {
        temp = thermocouple.getCelsius();

        // Reset error counter on successful read
        if (consecutive_errors > 0) {
            Serial.printf("✓ MAX6675 recovered after %lu errors\n", consecutive_errors);
            consecutive_errors = 0;
        }

        // Periodic success logging (every 30 seconds)
        if (millis() - last_success_log > 30000) {
            Serial.printf("MAX6675: Temperature %.2f°C\n", temp);
            last_success_log = millis();
        }
    } else {
        // Use a specific value to indicate an error
        temp = -999.0;
        consecutive_errors++;

        // Log errors, but not too frequently
        // Start logging after 3 consecutive errors, then every 5 seconds
        if (consecutive_errors >= 3 && (millis() - last_error_log) > 5000) {
            Serial.printf("⚠️ MAX6675 Error: %lu consecutive failures (status=0x%02X)\n",
                          consecutive_errors, status);
            last_error_log = millis();
        }
    }

    // Update the global variable
    set_var_temperature_ma6675(temp);
}