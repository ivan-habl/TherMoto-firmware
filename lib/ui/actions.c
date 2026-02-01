#include "actions.h"
#include "screens.h"
#include "storage_manager.h"
#include "ui.h"

#include "encoder.h"

// ============================================================================
// Screen Navigation Actions (declared in actions.h)
// ============================================================================

void action_to_setup_screen(lv_event_t *e) {
    lv_indev_set_group(my_indev, groups.encoder_group_screen_setup);
    // LVGL автоматически установит визуальное состояние фокуса
    lv_group_focus_obj(objects.key_to_main_page);
}

void action_to_main_screen(lv_event_t *e) {
    // Сохраняем настройки ТОЛЬКО если это не событие загрузки экрана (при старте)
    // Иначе мы перезапишем сохраненные настройки дефолтными значениями
    if (lv_event_get_code(e) != LV_EVENT_SCREEN_LOADED) {
        storage_save();
    }

    lv_indev_set_group(my_indev, groups.encoder_group_screen_main);
    // LVGL автоматически установит визуальное состояние фокуса
    lv_group_focus_obj(objects.key_to_settings_page);
}
// ============================================================================
// sTune UI Actions - Additional Functions for Flow Integration
// ============================================================================
// These functions are available for use in EEZ Studio Flow but are not
// declared in the auto-generated actions.h header. They provide convenient
// control over the autotune process from the UI.
//
// External references to vars.h functions to avoid modifying auto-generated
// headers while maintaining access to necessary variables.

extern bool get_var_toggle_stune(void);
extern void set_var_toggle_stune(bool value);

// Toggle autotune state (on <-> off)
void action_stune_toggle(lv_event_t *e) {
    (void)e;
    bool current_state = get_var_toggle_stune();
    set_var_toggle_stune(!current_state);
}

// Start autotune process
void action_stune_start(lv_event_t *e) {
    (void)e;
    set_var_toggle_stune(true);
}

// Stop autotune process
void action_stune_stop(lv_event_t *e) {
    (void)e;
    set_var_toggle_stune(false);
}

// ============================================================================
// Heater Toggle UI Actions
// ============================================================================
// These functions provide convenient control over the heater toggle from the UI.

extern bool get_var_toggle_heater(void);
extern void set_var_toggle_heater(bool value);

// Toggle heater state (on <-> off)
void action_heater_toggle(lv_event_t *e) {
    (void)e;
    bool current_state = get_var_toggle_heater();
    set_var_toggle_heater(!current_state);
}

// Turn heater on
void action_heater_on(lv_event_t *e) {
    (void)e;
    set_var_toggle_heater(true);
}

// Turn heater off
void action_heater_off(lv_event_t *e) {
    (void)e;
    set_var_toggle_heater(false);
}
