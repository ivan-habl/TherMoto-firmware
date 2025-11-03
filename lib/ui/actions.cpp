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

// Пустая функция-заглушка, чтобы удовлетворить линковщик.
// UI из EEZ-Studio все еще ссылается на нее.
extern "C" void action_get_encoder_event_type(lv_event_t *e) {
    // Ничего не делаем. Клик обрабатывается LVGL напрямую.
}