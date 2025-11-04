#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

#ifdef __cplusplus
extern "C" {
#endif

void pid_setup();
void pid_reset_emergency();
void pid_loop();

#ifdef __cplusplus
}
#endif

#endif // PID_CONTROLLER_H