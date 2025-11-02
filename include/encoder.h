#ifndef ENCODER_H
#define ENCODER_H

#include <lvgl.h> // ДОБАВЛЕНО: необходимо для lv_group_t
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void encoder_init();
void encoder_tick();
int32_t encoder_get_value();
lv_indev_t *encoder_get_indev();
void encoder_set_group(lv_group_t *g);
void encoder_set_sensitivity(uint16_t sensitivity); // Настройка чувствительности

#ifdef __cplusplus
}
#endif

#endif // ENCODER_H