#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations



// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_NONE
};

// Native global variables

extern float get_var_temperature_ma6675();
extern void set_var_temperature_ma6675(float value);
extern int32_t get_var_setpoint_temperature();
extern void set_var_setpoint_temperature(int32_t value);
extern bool get_var_toggle_stune();
extern void set_var_toggle_stune(bool value);
extern float get_var_pid_kp();
extern void set_var_pid_kp(float value);
extern float get_var_pid_ki();
extern void set_var_pid_ki(float value);
extern float get_var_pid_kd();
extern void set_var_pid_kd(float value);
extern int32_t get_var_pid_out();
extern void set_var_pid_out(int32_t value);
extern bool get_var_toggle_heater();
extern void set_var_toggle_heater(bool value);
extern int32_t get_var_stune_status();
extern void set_var_stune_status(int32_t value);
extern float get_var_pid_duty_percent();
extern void set_var_pid_duty_percent(float value);
extern bool get_var_pid_reset_emergency();
extern void set_var_pid_reset_emergency(bool value);
extern float get_var_pid_tune_time();
extern void set_var_pid_tune_time(float value);
extern int32_t get_var_stune_samples();
extern void set_var_stune_samples(int32_t value);
extern int32_t get_var_stune_current_sample();
extern void set_var_stune_current_sample(int32_t value);
extern float get_var_pid_tune_settle_remain();
extern void set_var_pid_tune_settle_remain(float value);


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/