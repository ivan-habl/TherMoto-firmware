#include "vars.h"

volatile float temperature_ma6675 = 0.0f;
volatile int32_t setpoint_temperature = 0;
volatile bool toggle_stune = false;
volatile bool toggle_heater = false;
volatile float pid_kp = 0.0f;
volatile float pid_ki = 0.0f;
volatile float pid_kd = 0.0f;
volatile uint8_t pid_out = 0;
volatile uint8_t stune_status = 0;
volatile float pid_duty_percent = 0.0f;
volatile bool reset_emergency_flag = false;

volatile float pid_tune_time = 0.0f;
volatile int32_t stune_samples;
volatile int32_t stune_current_sample;
volatile float pid_tune_settle_remain;

// ============================================================================
// Датчик температуры
// ============================================================================

float get_var_temperature_ma6675() {
    return temperature_ma6675;
}

void set_var_temperature_ma6675(float value) {
    temperature_ma6675 = value;
}

// ============================================================================
// Уставка температуры
// ============================================================================

int32_t get_var_setpoint_temperature() {
    return setpoint_temperature;
}

void set_var_setpoint_temperature(int32_t value) {
    setpoint_temperature = value;
}

// ============================================================================
// Интеграция sTune
// ============================================================================
// Управляемый из UI переключатель для автонастройки и сохранения коэффициентов PID

bool get_var_toggle_stune() {
    return toggle_stune;
}

void set_var_toggle_stune(bool value) {
    toggle_stune = value;
}

// ============================================================================
// Переключатель нагревателя
// ============================================================================
// Управляемый из UI переключатель для включения/выключения нагревателя

bool get_var_toggle_heater(void) {
    return toggle_heater;
}

void set_var_toggle_heater(bool value) {
    toggle_heater = value;
}

// ============================================================================
// Коэффициенты PID
// ============================================================================
// Хранит последние настроенные коэффициенты PID для отображения в UI и использования при следующей загрузке.
// Инициализировано 0.0f, что означает "не задано" (в коде используются значения по умолчанию).

float get_var_pid_kp() {
    return pid_kp * 1000.0f;
}

void set_var_pid_kp(float value) {
    pid_kp = value / 1000.0f;
}

float get_pid_kp_raw() {
    return pid_kp;
}

void set_pid_kp_raw(float value) {
    pid_kp = value;
}

float get_var_pid_ki() {
    return pid_ki * 1000.0f;
}

void set_var_pid_ki(float value) {
    pid_ki = value / 1000.0f;
}

float get_pid_ki_raw() {
    return pid_ki;
}

void set_pid_ki_raw(float value) {
    pid_ki = value;
}

float get_var_pid_kd() {
    return pid_kd * 1000.0f;
}

void set_var_pid_kd(float value) {
    pid_kd = value / 1000.0f;
}

float get_pid_kd_raw() {
    return pid_kd;
}

void set_pid_kd_raw(float value) {
    pid_kd = value;
}

// ============================================================================
// Выход PID (Состояние SSR)
// ============================================================================
// Отображает текущий выход PID-контроллера на SSR (Твердотельное реле).
// Диапазон: 0 (SSR выкл) до 255 (SSR полностью вкл/макс. скважность).

int32_t get_var_pid_out() {
    return (int32_t)pid_out;
}

void set_var_pid_out(int32_t value) {
    pid_out = (uint8_t)value;
}

// ============================================================================
// Индикатор статуса sTune
// ============================================================================
// Отображает текущий статус автонастройки:
// 0 = ожидание/выкл, 1 = выполняется, 2 = завершено

int32_t get_var_stune_status() {
    return (int32_t)stune_status;
}

void set_var_stune_status(int32_t value) {
    stune_status = (uint8_t)value;
}

// ============================================================================
// Процент скважности PID
// ============================================================================
// Отображает текущую скважность SSR в процентах (0-100%).
// Более удобно для пользователя, чем сырое значение pid_out.

float get_var_pid_duty_percent() {
    return pid_duty_percent;
}

void set_var_pid_duty_percent(float value) {
    pid_duty_percent = value;
}

// ============================================================================
// Флаг запроса сброса аварии
// ============================================================================
// Флаг, управляемый из UI, для запроса сброса аварийной остановки.
// Устанавливается в true из UI для сброса, автоматически очищается PID-контроллером.

bool get_var_pid_reset_emergency() {
    return reset_emergency_flag;
}

void set_var_pid_reset_emergency(bool value) {
    reset_emergency_flag = value;
}

// Время настройки PID

float get_var_pid_tune_time() {
    return pid_tune_time;
}

void set_var_pid_tune_time(float value) {
    pid_tune_time = value;
}

// Количество сэмплов для автонастройки

int32_t get_var_stune_samples() {
    return stune_samples;
}

void set_var_stune_samples(int32_t value) {
    stune_samples = value;
}

// Текущий сэмпл для автонастройки

int32_t get_var_stune_current_sample() {
    return stune_current_sample;
}

void set_var_stune_current_sample(int32_t value) {
    stune_current_sample = value;
}

// Оставшееся время стабилизации для автонастройки

float get_var_pid_tune_settle_remain() {
    return pid_tune_settle_remain;
}

void set_var_pid_tune_settle_remain(float value) {
    pid_tune_settle_remain = value;
}
