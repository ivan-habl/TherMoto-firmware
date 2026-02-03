#ifndef RAW_VARS_ACCESS_H
#define RAW_VARS_ACCESS_H

#ifdef __cplusplus
extern "C" {
#endif

// Raw getters/setters for internal logic (bypass UI scaling in vars.c)
extern float get_pid_kp_raw();
extern void set_pid_kp_raw(float value);
extern float get_pid_ki_raw();
extern void set_pid_ki_raw(float value);
extern float get_pid_kd_raw();
extern void set_pid_kd_raw(float value);

#ifdef __cplusplus
}
#endif

#endif // RAW_VARS_ACCESS_H