#include "display.h"
#include "encoder.h"
#include "max6675_sensor.h"
#include "pid_controller.h"
#include "screens.h"
#include "teleplot.h"
#include "ui.h"
#include <Arduino.h>

extern groups_t groups;

void setup() {
    Serial.begin(115200);
    delay(2000);

    Serial.println("\n\n=== ESP32-C3 LVGL Start ===");

    display_init();
    encoder_init();
    setup_max6675();
    ui_init();
    encoder_set_group(groups.encoder_group_screen_main);

    // Инициализация ПИД-регулятора (SSR на GPIO01, QuickPID)

    // Инициализация Teleplot для вывода графиков
    teleplot_init();
    pid_setup();

    Serial.println("=== Setup complete ===\n");
}

void loop() {
    // Опрос энкодера (EncButton требует регулярного polling)
    encoder_tick();
    loop_max6675();

    // Цикл ПИД-регулятора: вход = vars.temperature_ma6675, уставка = vars.setpoint_temperature
    pid_loop();

    // Обновление дисплея и LVGL таймеров
    // lv_timer_handler_run_in_period(5) внутри display_update()
    // уже управляет периодом обработки, vTaskDelay не нужен
    display_update();
}
