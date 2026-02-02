#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

groups_t groups;
static bool groups_created = false;

objects_t objects;
lv_obj_t *tick_value_change_obj;

static void event_handler_cb_screen_main_screen_main(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_SCREEN_LOAD_START) {
        // group: encoder_group_screen_main
        lv_group_remove_all_objs(groups.encoder_group_screen_main);
        lv_group_add_obj(groups.encoder_group_screen_main, objects.toggle_heater_screen_main);
        lv_group_add_obj(groups.encoder_group_screen_main, objects.key_enable_heater_screen_main);
        lv_group_add_obj(groups.encoder_group_screen_main, objects.key_to_settings_page);
        lv_group_add_obj(groups.encoder_group_screen_main, objects.gouge_setpoint_temperature_screen_main);
        // group: encoder_group_screen_setup
        lv_group_remove_all_objs(groups.encoder_group_screen_setup);
    }
    
    if (event == LV_EVENT_SCREEN_LOADED) {
        e->user_data = (void *)0;
        action_to_main_screen(e);
    }
}

static void event_handler_cb_screen_main_key_to_settings_page(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_screen_main_gouge_setpoint_temperature_screen_main(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_arc_get_value(ta);
            assignIntegerProperty(flowState, 6, 3, value, "Failed to assign Value in Arc widget");
        }
    }
}

static void event_handler_cb_screen_main_toggle_heater_screen_main(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            assignBooleanProperty(flowState, 8, 3, value, "Failed to assign Checked state");
        }
    }
}

static void event_handler_cb_screen_setup_screen_setup(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_SCREEN_LOAD_START) {
        // group: encoder_group_screen_main
        lv_group_remove_all_objs(groups.encoder_group_screen_main);
        // group: encoder_group_screen_setup
        lv_group_remove_all_objs(groups.encoder_group_screen_setup);
        lv_group_add_obj(groups.encoder_group_screen_setup, objects.switch_stune);
        lv_group_add_obj(groups.encoder_group_screen_setup, objects.key_to_main_page);
    }
    
    if (event == LV_EVENT_SCREEN_LOADED) {
        e->user_data = (void *)0;
        action_to_setup_screen(e);
    }
}

static void event_handler_cb_screen_setup_key_to_main_page(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_screen_setup_switch_stune(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            assignBooleanProperty(flowState, 7, 3, value, "Failed to assign Checked state");
        }
    }
}

void create_screen_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.screen_main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    lv_obj_add_event_cb(obj, event_handler_cb_screen_main_screen_main, LV_EVENT_ALL, flowState);
    lv_obj_add_state(obj, LV_STATE_FOCUS_KEY|LV_STATE_FOCUSED);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff09e0c9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(obj, LV_GRAD_DIR_VER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xffd4ab28), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // key_to_settings_page
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.key_to_settings_page = obj;
            lv_obj_set_pos(obj, 282, 3);
            lv_obj_set_size(obj, 35, 35);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_main_key_to_settings_page, LV_EVENT_ALL, flowState);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj1 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj2 = obj;
            lv_obj_set_pos(obj, 94, 3);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // PV
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.pv = obj;
            lv_obj_set_pos(obj, 25, 34);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 11, 86);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Уставка:");
        }
        {
            // gouge_setpoint_temperature_screen_main
            lv_obj_t *obj = lv_arc_create(parent_obj);
            objects.gouge_setpoint_temperature_screen_main = obj;
            lv_obj_set_pos(obj, 9, 7);
            lv_obj_set_size(obj, 83, 79);
            lv_arc_set_range(obj, 0, 300);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_main_gouge_setpoint_temperature_screen_main, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff2912d4), LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_obj_set_style_border_opa(obj, 128, LV_PART_MAIN | LV_STATE_FOCUSED);
        }
        {
            lv_obj_t *obj = lv_led_create(parent_obj);
            objects.obj0 = obj;
            lv_obj_set_pos(obj, 193, 59);
            lv_obj_set_size(obj, 32, 32);
            lv_led_set_color(obj, lv_color_hex(0xffff0028));
        }
        {
            // toggle_heater_screen_main
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.toggle_heater_screen_main = obj;
            lv_obj_set_pos(obj, 135, 53);
            lv_obj_set_size(obj, 50, 25);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_main_toggle_heater_screen_main, LV_EVENT_ALL, flowState);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj3 = obj;
            lv_obj_set_pos(obj, 233, 63);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // chart_temperature_main
            lv_obj_t *obj = lv_chart_create(parent_obj);
            objects.chart_temperature_main = obj;
            lv_obj_set_pos(obj, 34, 132);
            lv_obj_set_size(obj, 276, 81);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // vertical
            lv_obj_t *obj = lv_scale_create(parent_obj);
            objects.vertical = obj;
            lv_obj_set_pos(obj, 9, 133);
            lv_obj_set_size(obj, 25, 80);
            lv_scale_set_mode(obj, LV_SCALE_MODE_VERTICAL_LEFT);
            lv_scale_set_range(obj, 0, 300);
            lv_scale_set_total_tick_count(obj, 16);
            lv_scale_set_major_tick_every(obj, 5);
            lv_scale_set_label_show(obj, true);
            lv_obj_set_style_length(obj, 5, LV_PART_ITEMS | LV_STATE_DEFAULT);
            lv_obj_set_style_length(obj, 10, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_12, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // horisontal
            lv_obj_t *obj = lv_scale_create(parent_obj);
            objects.horisontal = obj;
            lv_obj_set_pos(obj, 35, 213);
            lv_obj_set_size(obj, 275, 1);
            lv_scale_set_mode(obj, LV_SCALE_MODE_HORIZONTAL_BOTTOM);
            lv_scale_set_range(obj, 0, 10);
            lv_scale_set_total_tick_count(obj, 51);
            lv_scale_set_major_tick_every(obj, 5);
            lv_scale_set_label_show(obj, true);
            lv_obj_set_style_length(obj, 5, LV_PART_ITEMS | LV_STATE_DEFAULT);
            lv_obj_set_style_length(obj, 10, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_12, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // key_enable_heater_screen_main
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.key_enable_heater_screen_main = obj;
            lv_obj_set_pos(obj, 124, 84);
            lv_obj_set_size(obj, 35, 35);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj4 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
    }
    
    tick_screen_screen_main();
}

void tick_screen_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    {
        const char *new_val = evalTextProperty(flowState, 2, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.obj1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj1;
            lv_label_set_text(objects.obj1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 3, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.obj2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj2;
            lv_label_set_text(objects.obj2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 4, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.pv);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.pv;
            lv_label_set_text(objects.pv, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = evalIntegerProperty(flowState, 6, 3, "Failed to evaluate Value in Arc widget");
        int32_t cur_val = lv_arc_get_value(objects.gouge_setpoint_temperature_screen_main);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.gouge_setpoint_temperature_screen_main;
            lv_arc_set_value(objects.gouge_setpoint_temperature_screen_main, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = evalIntegerProperty(flowState, 7, 3, "Failed to evaluate Brightness in Led widget");
        if (new_val < 0) new_val = 0;
        else if (new_val > 255) new_val = 255;
        int32_t cur_val = lv_led_get_brightness(objects.obj0);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj0;
            lv_led_set_brightness(objects.obj0, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 8, 3, "Failed to evaluate Checked state");
        bool cur_val = lv_obj_has_state(objects.toggle_heater_screen_main, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.toggle_heater_screen_main;
            if (new_val) lv_obj_add_state(objects.toggle_heater_screen_main, LV_STATE_CHECKED);
            else lv_obj_clear_state(objects.toggle_heater_screen_main, LV_STATE_CHECKED);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 9, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.obj3);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj3;
            lv_label_set_text(objects.obj3, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 14, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.obj4);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj4;
            lv_label_set_text(objects.obj4, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_screen_setup() {
    void *flowState = getFlowState(0, 1);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.screen_setup = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    lv_obj_add_event_cb(obj, event_handler_cb_screen_setup_screen_setup, LV_EVENT_ALL, flowState);
    {
        lv_obj_t *parent_obj = obj;
        {
            // key_to_main_page
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.key_to_main_page = obj;
            lv_obj_set_pos(obj, 216, 186);
            lv_obj_set_size(obj, 100, 50);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setup_key_to_main_page, LV_EVENT_ALL, flowState);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Главный\nэкран");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 115, 0);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Настройки");
        }
        {
            // kp
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.kp = obj;
            lv_obj_set_pos(obj, 34, 48);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // kp_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.kp_1 = obj;
            lv_obj_set_pos(obj, 34, 80);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // kp_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.kp_2 = obj;
            lv_obj_set_pos(obj, 34, 111);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // switch_stune
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.switch_stune = obj;
            lv_obj_set_pos(obj, 157, 81);
            lv_obj_set_size(obj, 50, 25);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setup_switch_stune, LV_EVENT_ALL, flowState);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 154, 49);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "sTune");
        }
    }
    
    tick_screen_screen_setup();
}

void tick_screen_screen_setup() {
    void *flowState = getFlowState(0, 1);
    (void)flowState;
    {
        const char *new_val = evalTextProperty(flowState, 4, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.kp);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.kp;
            lv_label_set_text(objects.kp, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 5, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.kp_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.kp_1;
            lv_label_set_text(objects.kp_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 6, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.kp_2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.kp_2;
            lv_label_set_text(objects.kp_2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 7, 3, "Failed to evaluate Checked state");
        bool cur_val = lv_obj_has_state(objects.switch_stune, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.switch_stune;
            if (new_val) lv_obj_add_state(objects.switch_stune, LV_STATE_CHECKED);
            else lv_obj_clear_state(objects.switch_stune, LV_STATE_CHECKED);
            tick_value_change_obj = NULL;
        }
    }
}


void ui_create_groups() {
    if (!groups_created) {
        groups.encoder_group_screen_main = lv_group_create();
        groups.encoder_group_screen_setup = lv_group_create();
        eez_flow_init_groups((lv_group_t **)&groups, sizeof(groups) / sizeof(lv_group_t *));
        groups_created = true;
    }
}

static const char *screen_names[] = { "screen_main", "screen_setup" };
static const char *object_names[] = { "screen_main", "screen_setup", "key_to_settings_page", "toggle_heater_screen_main", "key_to_main_page", "switch_stune", "pv", "gouge_setpoint_temperature_screen_main", "obj0", "chart_temperature_main", "vertical", "horisontal", "key_enable_heater_screen_main", "obj1", "obj2", "obj3", "obj4", "kp", "kp_1", "kp_2" };
static const char *group_names[] = { "encoder_group_screen_main", "encoder_group_screen_setup" };


typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_screen_main,
    tick_screen_screen_setup,
};
void tick_screen(int screen_index) {
    tick_screen_funcs[screen_index]();
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen_funcs[screenId - 1]();
}

lv_font_t *ui_font_roboto_variable_18;
lv_font_t *ui_font_roboto_variable_12;

void create_screens() {
    ui_font_roboto_variable_18 = lv_binfont_create("L:/ui_font_roboto_variable_18.bin");
    ui_font_roboto_variable_12 = lv_binfont_create("L:/ui_font_roboto_variable_12.bin");
    
    ui_create_groups();
    
    eez_flow_init_screen_names(screen_names, sizeof(screen_names) / sizeof(const char *));
    eez_flow_init_object_names(object_names, sizeof(object_names) / sizeof(const char *));
    eez_flow_init_group_names(group_names, sizeof(group_names) / sizeof(const char *));
    
    lv_disp_t *dispp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    create_screen_screen_main();
    create_screen_screen_setup();
}
