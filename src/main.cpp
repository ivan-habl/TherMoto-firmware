#include "display.h"
#include "encoder.h"
extern "C" {
#include "screens.h"
}
#include "ui.h"
#include <Arduino.h>

void setup() {
    Serial.begin(115200);

    display_init();
    encoder_init();

    ui_create_groups();
    ui_init();
}

void loop() {
    encoder_tick();
    display_update();
}