#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _groups_t {
    lv_group_t *encoder_group_screen_main;
    lv_group_t *encoder_group_screen_setup;
} groups_t;

extern groups_t groups;

void ui_create_groups();

typedef struct _objects_t {
    lv_obj_t *screen_main;
    lv_obj_t *screen_setup;
    lv_obj_t *key_to_settings_page;
    lv_obj_t *key_enable_heater_screen_main;
    lv_obj_t *key_to_main_page;
    lv_obj_t *switch_stune;
    lv_obj_t *chart_temperature_main;
    lv_obj_t *vertical;
    lv_obj_t *horisontal;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *obj2;
    lv_obj_t *current_temperature;
    lv_obj_t *target_temperature;
    lv_obj_t *obj3;
    lv_obj_t *obj4;
    lv_obj_t *obj5;
    lv_obj_t *obj6;
    lv_obj_t *obj7;
    lv_obj_t *obj8;
    lv_obj_t *obj9;
    lv_obj_t *kp;
    lv_obj_t *k_p;
    lv_obj_t *kp_1;
    lv_obj_t *k_i;
    lv_obj_t *kp_2;
    lv_obj_t *k_d;
    lv_obj_t *obj10;
    lv_obj_t *obj11;
    lv_obj_t *obj12;
} objects_t;

extern objects_t objects;

enum ScreensEnum {
    SCREEN_ID_SCREEN_MAIN = 1,
    SCREEN_ID_SCREEN_SETUP = 2,
};

void create_screen_screen_main();
void tick_screen_screen_main();

void create_screen_screen_setup();
void tick_screen_screen_setup();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/