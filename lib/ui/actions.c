#include "actions.h"
#include "screens.h"
#include "ui.h"

#include "encoder.h"

void action_to_setup_screen(lv_event_t *e) {
    lv_indev_set_group(my_indev, groups.encoder_group_screen_setup);
    // LVGL автоматически установит визуальное состояние фокуса
    lv_group_focus_obj(objects.key_to_main_page);
}

void action_to_main_screen(lv_event_t *e) {
    lv_indev_set_group(my_indev, groups.encoder_group_screen_main);
    // LVGL автоматически установит визуальное состояние фокуса
    lv_group_focus_obj(objects.key_to_settings_page);
}
