#include "display.h"
#include "LGFX_ST7789V.hpp"
#include "ui.h"

// -- Display
static LGFX_ST7789V gfx;
// Буфер для 10 строк дисплея
static lv_color_t buf[320 * 10];

// -- LVGL Tick
/* Display flushing */
void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    // Используем swap565_t для автоматической замены байтов при передаче
    gfx.startWrite();
    gfx.setAddrWindow(area->x1, area->y1, w, h);
    gfx.writePixels((lgfx::rgb565_t *)px_map, w * h);
    gfx.endWrite();

    lv_display_flush_ready(disp);
}

void display_init() {
    // Инициализация дисплея
    gfx.begin(); // gfx.init() is deprecated, using gfx.begin()
    gfx.setRotation(2);
    gfx.setBrightness(255);

    // Инициализация LVGL
    lv_init();

    // Создание дисплея
    lv_display_t *disp = lv_display_create(320, 240);
    lv_display_set_default(disp);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(disp, my_disp_flush);

    // LVGL 9.4: используем простые буферы
    lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
}

void display_update() {
    static uint32_t last_tick = 0;
    const uint32_t LV_TICK_PERIOD_MS = 5;

    ui_tick();
    lv_timer_handler();

    if (millis() - last_tick >= LV_TICK_PERIOD_MS) {
        lv_tick_inc(LV_TICK_PERIOD_MS);
        last_tick = millis();
    }
}