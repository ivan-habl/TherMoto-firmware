#include "ui_logic.h"
#include "screens.h" // Доступ к объектам UI (objects.chart_temperature_main)
#include <Arduino.h>
#include <lvgl.h>

// Статические переменные для хранения указателей на серии данных
static lv_chart_series_t *ser_setpoint = NULL;
static lv_chart_series_t *ser_process = NULL;

// Таймер для ограничения частоты обновления графика
static uint32_t last_chart_update = 0;

void ui_logic_init(void) {
    Serial.println("DEBUG: ui_logic_init started - fixing Spinboxes");

    // Override Spinbox settings to fix EEZ Studio generation issues
    if (objects.target_temperature) {
        lv_spinbox_set_digit_count(objects.target_temperature, 3);
        lv_spinbox_set_dec_point_pos(objects.target_temperature, 0);
        lv_spinbox_set_range(objects.target_temperature, 0, 350);
    }
    if (objects.k_p) {
        lv_spinbox_set_digit_count(objects.k_p, 5);
        lv_spinbox_set_dec_point_pos(objects.k_p, 2);
        lv_spinbox_set_range(objects.k_p, 0, 99999);
    }
    if (objects.k_i) {
        lv_spinbox_set_digit_count(objects.k_i, 5);
        lv_spinbox_set_dec_point_pos(objects.k_i, 2);
        lv_spinbox_set_range(objects.k_i, 0, 99999);
    }
    if (objects.k_d) {
        lv_spinbox_set_digit_count(objects.k_d, 5);
        lv_spinbox_set_dec_point_pos(objects.k_d, 2);
        lv_spinbox_set_range(objects.k_d, 0, 99999);
    }

    Serial.println("DEBUG: Spinboxes fixed");

    if (objects.chart_temperature_main == NULL) {
        Serial.println("UI Logic: Error - chart_temperature_main is NULL");
        return;
    }

    // 1. Настройка типа и режима графика
    lv_chart_set_type(objects.chart_temperature_main, LV_CHART_TYPE_LINE);
    lv_chart_set_update_mode(objects.chart_temperature_main, LV_CHART_UPDATE_MODE_SHIFT);

    // 2. Настройка сетки (опционально)
    // Разлиновка графика согласно шкалам:
    // Ось Y: 3 основных интервала (0-100, 100-200, 200-300) -> 4 линии сетки
    // Ось X: 10 основных интервалов -> 11 линий сетки
    lv_chart_set_div_line_count(objects.chart_temperature_main, 4, 11);

    // Настройка шкал (переопределяем значения из EEZ Studio для соответствия требованиям)
    if (objects.vertical) {
        lv_scale_set_range(objects.vertical, 0, 300);
        lv_scale_set_total_tick_count(objects.vertical, 16); // 15 интервалов по 20 единиц
        lv_scale_set_major_tick_every(objects.vertical, 5);  // Основные каждые 100 (5 * 20)
    }

    if (objects.horisontal) {
        lv_scale_set_range(objects.horisontal, 0, 10);
        lv_scale_set_total_tick_count(objects.horisontal, 51); // 50 интервалов (10 * 5)
        lv_scale_set_major_tick_every(objects.horisontal, 5);  // Основные каждое целое число
    }

    // 3. Настройка диапазона и количества точек
    lv_chart_set_range(objects.chart_temperature_main, LV_CHART_AXIS_PRIMARY_Y, CHART_RANGE_MIN, CHART_RANGE_MAX);
    lv_chart_set_point_count(objects.chart_temperature_main, CHART_POINT_COUNT);

    // 4. Добавление серий данных
    // Уставка - Зеленый
    ser_setpoint = lv_chart_add_series(objects.chart_temperature_main, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);

    // Текущая температура - Красный
    ser_process = lv_chart_add_series(objects.chart_temperature_main, lv_palette_main(LV_PALETTE_RED), LV_CHART_AXIS_PRIMARY_Y);

    // Очистка истории графика от мусора (заполняем нулями)
    lv_chart_set_all_value(objects.chart_temperature_main, ser_setpoint, 0);
    lv_chart_set_all_value(objects.chart_temperature_main, ser_process, 0);

    Serial.println("UI Logic: Chart initialized with 2 series");
}

void ui_update_charts(float setpoint, float current) {
    // Проверка наличия объекта и серий
    if (objects.chart_temperature_main == NULL || ser_setpoint == NULL || ser_process == NULL) {
        return;
    }

    // Ограничение частоты обновления
    uint32_t now = millis();
    if (now - last_chart_update < CHART_UPDATE_PERIOD_MS) {
        return;
    }
    last_chart_update = now;

    // Добавление новых значений (сдвиг графика)
    lv_chart_set_next_value(objects.chart_temperature_main, ser_setpoint, (int32_t)setpoint);
    lv_chart_set_next_value(objects.chart_temperature_main, ser_process, (int32_t)current);
}
