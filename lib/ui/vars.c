#include "vars.h"

// ============================================================================
// Native Variables - Temperature Sensor
// ============================================================================

volatile float temperature_ma6675;

float get_var_temperature_ma6675() {
    return temperature_ma6675;
}

void set_var_temperature_ma6675(float value) {
    temperature_ma6675 = value;
}

// ============================================================================
// Native Variables - Setpoint Temperature
// ============================================================================

volatile int32_t setpoint_temperature;

int32_t get_var_setpoint_temperature() {
    return setpoint_temperature;
}

void set_var_setpoint_temperature(int32_t value) {
    setpoint_temperature = value;
}

// ============================================================================
// Native Variables - sTune Integration
// ============================================================================
// UI-controlled toggle for autotune and persistent PID coefficients storage

volatile bool toggle_stune = false;

bool get_var_toggle_stune() {
    return toggle_stune;
}

void set_var_toggle_stune(bool value) {
    toggle_stune = value;
}

// ============================================================================
// Native Variables - Heater Toggle
// ============================================================================
// UI-controlled toggle for enabling/disabling the heater

volatile bool toggle_heater = true;

bool get_var_toggle_heater(void) {
    return toggle_heater;
}

void set_var_toggle_heater(bool value) {
    toggle_heater = value;
}

// ============================================================================
// Native Variables - PID Coefficients
// ============================================================================
// Stores last tuned PID coefficients for UI display and reuse on next boot.
// Initialized to 0.0f to indicate "not set" (fallback to defaults in code).

volatile float pid_kp = 0.0f;
volatile float pid_ki = 0.0f;
volatile float pid_kd = 0.0f;

float get_var_pid_kp() {
    return pid_kp;
}

void set_var_pid_kp(float value) {
    pid_kp = value;
}

float get_var_pid_ki() {
    return pid_ki;
}

void set_var_pid_ki(float value) {
    pid_ki = value;
}

float get_var_pid_kd() {
    return pid_kd;
}

void set_var_pid_kd(float value) {
    pid_kd = value;
}

// ============================================================================
// Native Variables - PID Output (SSR State)
// ============================================================================
// Displays current PID controller output to SSR (Solid State Relay).
// Range: 0 (SSR off) to 255 (SSR fully on/max duty cycle).

volatile uint8_t pid_out = 0;

int32_t get_var_pid_out() {
    return (int32_t)pid_out;
}

void set_var_pid_out(int32_t value) {
    pid_out = (uint8_t)value;
}

// ============================================================================
// Native Variables - sTune Status Indicator
// ============================================================================
// Displays current autotune status:
// 0 = idle/off, 1 = running, 2 = completed

volatile uint8_t stune_status = 0;

int32_t get_var_stune_status() {
    return (int32_t)stune_status;
}

void set_var_stune_status(int32_t value) {
    stune_status = (uint8_t)value;
}

// ============================================================================
// Native Variables - PID Duty Percent
// ============================================================================
// Displays current SSR duty cycle as percentage (0-100%).
// More user-friendly than raw pid_out value.

volatile float pid_duty_percent = 0.0f;

float get_var_pid_duty_percent() {
    return pid_duty_percent;
}

void set_var_pid_duty_percent(float value) {
    pid_duty_percent = value;
}

// ============================================================================
// Native Variables - Emergency Reset Request Flag
// ============================================================================
// UI-controlled flag to request emergency stop reset.
// Set to true from UI to trigger reset, cleared automatically by PID controller.

volatile bool reset_emergency_flag = false;

bool get_var_pid_reset_emergency() {
    return reset_emergency_flag;
}

void set_var_pid_reset_emergency(bool value) {
    reset_emergency_flag = value;
}
