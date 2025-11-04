#include "encoder.h"
#include <Arduino.h>
#include <EncButton.h>

// -- Pins
#define ENCODER_A_PIN 18
#define ENCODER_B_PIN 19
#define ENCODER_SW_PIN 12

static uint16_t encoder_sensitivity = 1; // По умолчанию 1:1

// -- Encoder
EncButton enc(ENCODER_A_PIN, ENCODER_B_PIN, ENCODER_SW_PIN);

// -- Button event handling
static encoder_button_callback_t button_callback = nullptr;
static encoder_event_t last_button_event = ENCODER_EVENT_NONE;
static volatile bool button_event_updated = false;

// -- Thread safety for encoder counter
// Копия счетчика для атомарного чтения
static volatile int32_t safe_counter = 0;

lv_indev_t *my_indev = nullptr;

void encoder_set_sensitivity(uint16_t sensitivity) {
    encoder_sensitivity = sensitivity;
}

// Эта функция будет вызываться LVGL
void my_encoder_read(lv_indev_t *indev_drv, lv_indev_data_t *data) {
    static int32_t last_counter = 0;

    // Атомарное чтение volatile переменной
    int32_t current_counter = safe_counter;

    int32_t diff = (current_counter - last_counter) * encoder_sensitivity;

    if (diff > 4)
        diff = 4;
    if (diff < -4)
        diff = -4;

    data->enc_diff = diff;
    last_counter = current_counter;

    data->state = enc.pressing() ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

void encoder_init() {
    my_indev = lv_indev_create();
    lv_indev_set_type(my_indev, LV_INDEV_TYPE_ENCODER);
    lv_indev_set_read_cb(my_indev, my_encoder_read);

    Serial.println("Encoder initialized");
}

void encoder_set_group(lv_group_t *g) {
    if (my_indev != nullptr && g != nullptr) {
        lv_indev_set_group(my_indev, g);
        Serial.print("Encoder group switched. Objects in group: ");
        Serial.println(lv_group_get_obj_count(g));
    }
}

lv_indev_t *encoder_get_indev() {
    return my_indev;
}

// Эта функция будет вызываться из loop()
void encoder_tick() {
    enc.tick();

    // Обновляем безопасную копию счетчика после tick()
    safe_counter = enc.counter;

    // Обработка событий кнопки
    encoder_event_t event = ENCODER_EVENT_NONE;
    if (enc.click()) {
        event = ENCODER_EVENT_CLICK;
    } else if (enc.hold()) {
        event = ENCODER_EVENT_HOLD;
    } else if (enc.pressing()) {
        event = ENCODER_EVENT_PRESSING;
    }

    if (event != ENCODER_EVENT_NONE) {
        last_button_event = event;
        button_event_updated = true;
        if (button_callback != nullptr) {
            button_callback(event);
        }
    }
}

int32_t encoder_get_value() {
    return safe_counter; // Возврат безопасной копии
}

// ============================================================================
// Button event handling functions
// ============================================================================

void encoder_set_button_callback(encoder_button_callback_t callback) {
    button_callback = callback;
}

encoder_event_t encoder_get_button_event() {
    if (button_event_updated) {
        button_event_updated = false;
        return last_button_event;
    }
    return ENCODER_EVENT_NONE;
}

void encoder_clear_button_event() {
    last_button_event = ENCODER_EVENT_NONE;
    button_event_updated = false;
}

bool encoder_is_button_pressed() {
    return enc.pressing();
}