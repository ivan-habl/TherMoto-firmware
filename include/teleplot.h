#ifndef TELEPLOT_H
#define TELEPLOT_H

// Определите TELEPLOT_ENABLE как 0 в platformio.ini или здесь, чтобы отключить логирование
#ifndef TELEPLOT_ENABLE
#define TELEPLOT_ENABLE 1
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if TELEPLOT_ENABLE

/**
 * @brief Инициализация Teleplot (проверка, что Serial готов)
 */
void teleplot_init();

/**
 * @brief Вывод данных PID контроллера в формате Teleplot
 *
 * @param setpoint Уставка температуры
 * @param process_value Текущая температура процесса
 * @param output Выход PID контроллера
 * @param p_term P-составляющая
 * @param i_term I-составляющая
 * @param d_term D-составляющая
 */
void teleplot_update_pid(float setpoint, float process_value, float output,
                         float p_term, float i_term, float d_term);

/**
 * @brief Вывод отдельной переменной в Teleplot
 *
 * @param name Имя переменной (без ">")
 * @param value Значение
 */
void teleplot_plot(const char *name, float value);

/**
 * @brief Включить/выключить вывод в Teleplot
 *
 * @param enabled true - включить, false - выключить
 */
void teleplot_set_enabled(bool enabled);

/**
 * @brief Проверить, включен ли вывод
 *
 * @return true если вывод включен
 */
bool teleplot_is_enabled();

#else // TELEPLOT_ENABLE == 0

static inline void teleplot_init() {}
static inline void teleplot_update_pid(float setpoint, float process_value, float output,
                                       float p_term, float i_term, float d_term) {
    (void)setpoint;
    (void)process_value;
    (void)output;
    (void)p_term;
    (void)i_term;
    (void)d_term;
}
static inline void teleplot_plot(const char *name, float value) {
    (void)name;
    (void)value;
}
static inline void teleplot_set_enabled(bool enabled) {
    (void)enabled;
}
static inline bool teleplot_is_enabled() {
    return false;
}

#endif // TELEPLOT_ENABLE

#ifdef __cplusplus
}
#endif

#endif // TELEPLOT_H
