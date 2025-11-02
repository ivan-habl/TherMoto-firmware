#include "display.h"
#include "encoder.h"
extern "C" {
#include "screens.h"
}
#include "ui.h"
#include <Arduino.h>

void setup() {
    Serial.begin(115200);
    delay(2000);

    Serial.println("\n\n=== ESP32-C3 LVGL Start ===");
    Serial.printf("Free heap: %d bytes\n", ESP.getFreeHeap());

    display_init();
    Serial.printf("After display_init, free heap: %d bytes\n", ESP.getFreeHeap());

    encoder_init();
    Serial.println("Encoder initialized");

    ui_create_groups();
    Serial.println("UI groups created");

    ui_init();
    Serial.println("UI initialized");

    lv_obj_invalidate(lv_screen_active());
    lv_refr_now(NULL);

    Serial.printf("Final free heap: %d bytes\n", ESP.getFreeHeap());
    Serial.println("=== Setup complete ===\n");
}

void loop() {
    // Убираем encoder_tick() отсюда - теперь вызывается в my_encoder_read()
    display_update();
    delay(1); // 1мс = 1000 Гц обновления
}
