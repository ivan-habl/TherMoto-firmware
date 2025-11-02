#include "actions.h"
#include "encoder.h"
#include "screens.h"
#include <Arduino.h>

extern "C" void action_encoder_screen_main(lv_event_t *e) {
    Serial.println("=== Screen Main Loaded Event ===");

    // Группа теперь устанавливается в main.cpp
    Serial.println("Group is now set in main.cpp");
}