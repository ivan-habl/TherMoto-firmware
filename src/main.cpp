#include "display.h"
#include "encoder.h"
#include "screens.h"
#include "ui.h"
#include <Arduino.h>

extern groups_t groups;

void setup() {
    Serial.begin(115200);
    delay(2000);

    Serial.println("\n\n=== ESP32-C3 LVGL Start ===");

    display_init();
    encoder_init();
    ui_init();
    encoder_set_group(groups.encoder_group_screen_main);

    Serial.println("=== Setup complete ===\n");
}

void loop() {
    // Опрос энкодера (частый вызов важен для EncButton)
    encoder_tick();

    // Обновление дисплея и обработка таймеров LVGL
    display_update();

    // Пауза, соответствующая периоду LVGL.
    // Это более эффективный способ, чем vTaskDelay(1) в данном контексте.
    vTaskDelay(5);
}
