#ifndef ENCODER_H
#define ENCODER_H

#include <lvgl.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Типы событий кнопки энкодера
typedef enum {
    ENCODER_EVENT_NONE = 0,
    ENCODER_EVENT_CLICK,   // Быстрый клик
    ENCODER_EVENT_HOLD,    // Длинное нажатие
    ENCODER_EVENT_PRESSING // Кнопка удерживается
} encoder_event_t;

// Callback для обработки событий кнопки
typedef void (*encoder_button_callback_t)(encoder_event_t event);

void encoder_init();
void encoder_tick();
int32_t encoder_get_value();
lv_indev_t *encoder_get_indev();
void encoder_set_group(lv_group_t *g);
void encoder_set_sensitivity(uint16_t sensitivity);

extern lv_indev_t *my_indev;

// Новые функции для обработки событий кнопки
void encoder_set_button_callback(encoder_button_callback_t callback);
encoder_event_t encoder_get_button_event();
void encoder_clear_button_event();
bool encoder_is_button_pressed();

#ifdef __cplusplus
}
#endif

#endif // ENCODER_H