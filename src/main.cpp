#include "display.h"
#include "encoder.h"
#include "max6675_sensor.h"
#include "pid_controller.h"
#include "screens.h"
#include "setup.h"
#include "storage_manager.h"
#include "teleplot.h"
#include "ui.h"
#include "ui_logic.h"
#include "vars.h"
#include <Arduino.h>
#include <esp_task_wdt.h>

extern groups_t groups;

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    delay(1000);

    Serial.println("\n\n=== ESP32-C3 LVGL Start ===");

    // Initialize Hardware Watchdog Timer (10 seconds timeout)
    esp_task_wdt_config_t wdt_config = {
        .timeout_ms = WDT_TIMEOUT_MS, // 10 seconds
        .idle_core_mask = 0,
        .trigger_panic = true};
    esp_task_wdt_init(&wdt_config);
    esp_task_wdt_add(NULL); // Add current task to WDT
    Serial.println("Hardware Watchdog: Enabled (10s timeout)");

    display_init();
    encoder_init();
    setup_max6675();

    // Инициализация файловой системы (до UI, чтобы работали картинки/шрифты)
    storage_init();

    ui_init();
    ui_logic_init(); // Инициализация графиков

    // Загрузка настроек (после UI, чтобы перезаписать дефолтные значения)
    storage_load();

    encoder_set_group(groups.encoder_group_screen_main);

    // Инициализация ПИД-регулятора (SSR на GPIO01, QuickPID)

    // Инициализация Teleplot для вывода графиков
    teleplot_init();
    pid_setup();

    Serial.println("=== Setup complete ===\n");
}

void loop() {
    // Reset watchdog at the start of each loop iteration
    esp_task_wdt_reset();

    // Опрос энкодера (EncButton требует регулярного polling)
    encoder_tick();
    storage_tick(); // Проверка отложенного сохранения настроек
    loop_max6675();

    // PID now runs on timers (pidComputeTimer and pidOutputTimer)
    // No need to call pid_loop() here anymore

    // Обновление графиков (берёт текущие значения из переменных UI)
    ui_update_charts((float)get_var_setpoint_temperature(), get_var_temperature_ma6675());

    // Обновление дисплея и LVGL таймеров
    // lv_timer_handler_run_in_period(5) внутри display_update()
    // уже управляет периодом обработки, vTaskDelay не нужен
    display_update();
}
