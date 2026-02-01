#include "teleplot.h"
#include <Arduino.h>

#if TELEPLOT_ENABLE

// Флаг включения вывода в Teleplot
static bool s_enabled = true;

// Интервал вывода данных (мс) - не чаще раз в 2.5с для избежания спама
#ifndef TELEPLOT_UPDATE_INTERVAL_MS
#define TELEPLOT_UPDATE_INTERVAL_MS 250UL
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
    // Выводим все данные одним пакетом (пачкой)
    // Используем \r\n для полной совместимости с поведением Serial.println,
    // так как некоторые парсеры могут ожидать возврат каретки.

    float error = setpoint - process_value;

    Serial.printf(">setpoint:%.2f\r\n>pv:%.2f\r\n>output:%.2f\r\n>p_term:%.4f\r\n>i_term:%.4f\r\n>d_term:%.4f\r\n>error:%.2f\r\n",
                  setpoint, process_value, output, p_term, i_term, d_term, error);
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

#endif // TELEPLOT_ENABLE
