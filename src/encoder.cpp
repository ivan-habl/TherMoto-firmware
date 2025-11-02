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

static lv_indev_t *indev = nullptr;

void encoder_set_sensitivity(uint16_t sensitivity) {
    encoder_sensitivity = sensitivity;
}

void my_encoder_read(lv_indev_t *indev_drv, lv_indev_data_t *data) {
    enc.tick();

    static int32_t last_counter = 0;
    int32_t current_counter = enc.counter;

    int32_t diff = (current_counter - last_counter) * encoder_sensitivity;

    // Ограничение для предотвращения пропусков UI
    if (diff > 4)
        diff = 4;
    if (diff < -4)
        diff = -4;

    data->enc_diff = diff;
    last_counter = current_counter;

    data->state = enc.pressing() ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

void encoder_init() {
    indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_ENCODER);
    lv_indev_set_read_cb(indev, my_encoder_read);

    Serial.println("Encoder initialized");
}

void encoder_set_group(lv_group_t *g) {
    if (indev != nullptr && g != nullptr) {
        lv_indev_set_group(indev, g);

        Serial.print("Encoder group switched. Objects in group: ");
        Serial.println(lv_group_get_obj_count(g));
    } else {
        if (indev == nullptr) {
            Serial.println("ERROR: Encoder indev is NULL!");
        }
        if (g == nullptr) {
            Serial.println("ERROR: Group is NULL!");
        }
    }
}

lv_indev_t *encoder_get_indev() {
    return indev;
}

void encoder_tick() {
    enc.tick();
}

int32_t encoder_get_value() {
    return enc.counter;
}