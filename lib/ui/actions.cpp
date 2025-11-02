#include "actions.h"
#include "encoder.h"
#include "screens.h"
#include <Arduino.h>

extern "C" void action_encoder_screen_main(lv_event_t *e) {
    Serial.println("=== Screen Main Loaded ===");
    encoder_set_group(groups.encoder_group_screen_main);
}

extern "C" void action_encoder_screen_setup(lv_event_t *e) {
    Serial.println("=== Screen Setup Loaded ===");
    encoder_set_group(groups.encoder_group_screen_setup);
}