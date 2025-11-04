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
        lv_group_add_obj(groups.encoder_group_screen_main, objects.key_to_settings_page);
        lv_group_add_obj(groups.encoder_group_screen_main, objects.key_temp_0);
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
        flowPropagateValueLVGLEvent(flowState, 3, 0, e);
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
        lv_group_add_obj(groups.encoder_group_screen_setup, objects.forward_1);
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

void create_screen_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.screen_main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    lv_obj_add_event_cb(obj, event_handler_cb_screen_main_screen_main, LV_EVENT_ALL, flowState);
    lv_obj_add_state(obj, LV_STATE_FOCUS_KEY);
    {
        lv_obj_t *parent_obj = obj;
        {
            // key_temp_0
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.key_temp_0 = obj;
            lv_obj_set_pos(obj, 10, 180);
            lv_obj_set_size(obj, 100, 50);
            lv_obj_set_style_text_font(obj, &ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Назад");
                }
            }
        }
        {
            // key_to_settings_page
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.key_to_settings_page = obj;
            lv_obj_set_pos(obj, 211, 180);
            lv_obj_set_size(obj, 100, 50);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_main_key_to_settings_page, LV_EVENT_ALL, flowState);
            lv_obj_set_style_text_font(obj, &ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Настройки");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 96, 12);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Главный экран");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj0 = obj;
            lv_obj_set_pos(obj, 120, 88);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
    }
    
    tick_screen_screen_main();
}

void tick_screen_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    {
        const char *new_val = evalTextProperty(flowState, 6, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.obj0);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj0;
            lv_label_set_text(objects.obj0, new_val);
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
            lv_obj_set_pos(obj, 13, 180);
            lv_obj_set_size(obj, 100, 50);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setup_key_to_main_page, LV_EVENT_ALL, flowState);
            lv_obj_set_style_text_font(obj, &ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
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
            // forward_1
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.forward_1 = obj;
            lv_obj_set_pos(obj, 209, 180);
            lv_obj_set_size(obj, 100, 50);
            lv_obj_set_style_text_font(obj, &ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Вперед");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 115, 12);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_roboto_variable_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Настройки");
        }
    }
    
    tick_screen_screen_setup();
}

void tick_screen_screen_setup() {
    void *flowState = getFlowState(0, 1);
    (void)flowState;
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
static const char *object_names[] = { "screen_main", "screen_setup", "key_to_settings_page", "key_to_main_page", "key_temp_0", "obj0", "forward_1" };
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

void create_screens() {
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
