#include "teleplot.h"
#include <Arduino.h>

// Флаг включения вывода в Teleplot
static bool s_enabled = true;

// Интервал вывода данных (мс) - не чаще раз в 100мс для избежания спама
#ifndef TELEPLOT_UPDATE_INTERVAL_MS
#define TELEPLOT_UPDATE_INTERVAL_MS 100UL
#endif

static unsigned long s_last_update_time = 0;

void teleplot_init() {
    // Serial должен быть уже инициализирован в main
    if (!Serial) {
        // Попытка инициализации, если еще не было
        Serial.begin(115200);
        delay(100);
    }

    // Вывод информационного сообщения
    Serial.println("=== Teleplot initialized ===");
    Serial.println("Available plots:");
    Serial.println("  - setpoint: Temperature setpoint");
    Serial.println("  - pv: Process value (actual temperature)");
    Serial.println("  - output: PID output (0-100%)");
    Serial.println("  - p_term: Proportional term");
    Serial.println("  - i_term: Integral term");
    Serial.println("  - d_term: Derivative term");
    Serial.println("=============================");
}

void teleplot_update_pid(float setpoint, float process_value, float output,
                         float p_term, float i_term, float d_term) {
    if (!s_enabled) {
        return;
    }

    // Ограничение частоты вывода
    unsigned long now = millis();
    if ((now - s_last_update_time) < TELEPLOT_UPDATE_INTERVAL_MS) {
        return;
    }
    s_last_update_time = now;

    // Вывод данных в формате Teleplot
    // Формат: >имя_переменной:значение

    // Уставка температуры
    Serial.print(">setpoint:");
    Serial.println(setpoint, 2);

    // Текущая температура процесса
    Serial.print(">pv:");
    Serial.println(process_value, 2);

    // Выход PID контроллера (0-100%)
    Serial.print(">output:");
    Serial.println(output, 2);

    // P-составляющая
    Serial.print(">p_term:");
    Serial.println(p_term, 4);

    // I-составляющая
    Serial.print(">i_term:");
    Serial.println(i_term, 4);

    // D-составляющая
    Serial.print(">d_term:");
    Serial.println(d_term, 4);

    // Можно добавить ошибку регулирования
    float error = setpoint - process_value;
    Serial.print(">error:");
    Serial.println(error, 2);
}

void teleplot_plot(const char *name, float value) {
    if (!s_enabled) {
        return;
    }

    if (name == nullptr) {
        return;
    }

    Serial.print(">");
    Serial.print(name);
    Serial.print(":");
    Serial.println(value, 4);
}

void teleplot_set_enabled(bool enabled) {
    s_enabled = enabled;

    if (enabled) {
        Serial.println("Teleplot output: ENABLED");
    } else {
        Serial.println("Teleplot output: DISABLED");
    }
}

bool teleplot_is_enabled() {
    return s_enabled;
}