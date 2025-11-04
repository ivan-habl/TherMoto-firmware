#include "max6675_sensor.h"
#include "max6675.h"
#include "vars.h"
#include <Arduino.h>

// GPIOs for software SPI
#define SCK_PIN 5
#define CS_PIN 4
#define SO_PIN 0

MAX6675 thermocouple(CS_PIN, SO_PIN, SCK_PIN);

void setup_max6675() {
    // We can add a small delay to allow the sensor to stabilize.
    delay(500);
    thermocouple.begin();
}

void loop_max6675() {
    // Read the temperature from the thermocouple
    uint8_t status = thermocouple.read();
    float temp;

    if (status == STATUS_OK) {
        temp = thermocouple.getCelsius();
    } else {
        // Use a specific value to indicate an error
        temp = -999.0;
    }

    // Update the global variable
    set_var_temperature_ma6675(temp);
}