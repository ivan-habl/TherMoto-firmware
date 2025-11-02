#include "display.h"
#include "LGFX_ST7789V.hpp"
#include "ui.h"

static LGFX_ST7789V gfx;
// Рекомендуемый размер: 1/10 экрана = 320*240/10 = 7680 пикселей
// Но для лучшей производительности используем 1/5 или 1/3 экрана
static lv_color_t buf[320 * 240 / 5]; // 15360 пикселей = 30720 байт (RGB565)

void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    gfx.startWrite();
    gfx.setAddrWindow(area->x1, area->y1, w, h);
    gfx.setSwapBytes(true);
    gfx.writePixels((uint16_t *)px_map, w * h);
    gfx.endWrite();

    lv_display_flush_ready(disp);
}

void display_init() {
    Serial.println("Display init: START");

    gfx.begin();
    Serial.println("Display init: LovyanGFX initialized");

    gfx.setRotation(2);
    gfx.setBrightness(255);

    gfx.fillScreen(TFT_RED);
    delay(500);
    gfx.fillScreen(TFT_BLACK);
    Serial.println("Display init: Hardware test OK");

    lv_init();
    Serial.println("Display init: LVGL initialized");

    lv_tick_set_cb(millis);
    Serial.println("Display init: Tick callback set");

    lv_display_t *disp = lv_display_create(320, 240);
    if (disp == NULL) {
        Serial.println("Display init: ERROR - lv_display_create failed!");
        return;
    }
    Serial.println("Display init: Display created");

    lv_display_set_default(disp);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

    Serial.printf("Display init: Buffer set (%d bytes)\n", sizeof(buf));
    Serial.println("Display init: COMPLETE");
}

void display_update() {
    // UI логика ПЕРЕД обработкой таймеров
    ui_tick();

    // lv_timer_handler_run_in_period() вызывает lv_timer_handler()
    // только если прошло >= 5мс с последнего вызова
    lv_timer_handler_run_in_period(5);
}
