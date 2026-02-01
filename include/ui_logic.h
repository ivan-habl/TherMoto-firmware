#ifndef UI_LOGIC_H
#define UI_LOGIC_H

#ifdef __cplusplus
extern "C" {
#endif

// Конфигурация графика
#define CHART_RANGE_MIN 0
#define CHART_RANGE_MAX 300
#define CHART_POINT_COUNT 300
// Для 10 минут истории (600 сек) при 300 точках: 600 / 300 = 2 секунды на точку
#define CHART_UPDATE_PERIOD_MS 2000

// Инициализация логики UI (графиков и т.д.)
void ui_logic_init(void);

// Обновление данных на графиках
// setpoint - уставка температуры
// current - текущая температура
void ui_update_charts(float setpoint, float current);

#ifdef __cplusplus
}
#endif

#endif // UI_LOGIC_H
