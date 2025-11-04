#ifndef TELEPLOT_H
#define TELEPLOT_H

#ifdef __cplusplus
extern "C" {
#endif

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

#ifdef __cplusplus
}
#endif

#endif // TELEPLOT_H