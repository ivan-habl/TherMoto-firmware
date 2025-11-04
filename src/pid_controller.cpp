#include "pid_controller.h"
#include "vars.h"
#include <Arduino.h>
#include <QuickPID.h>
#include <sTune.h>

// Prototypes for added UI vars (kept in vars.c)
extern "C" {
bool get_var_toggle_stune();
void set_var_toggle_stune(bool value);

float get_var_pid_kp();
void set_var_pid_kp(float v);
float get_var_pid_ki();
void set_var_pid_ki(float v);
float get_var_pid_kd();
void set_var_pid_kd(float v);
}

// SSR pin on GPIO01
#ifndef SSR_PIN
#define SSR_PIN 1
#endif

// Time-proportional control window (ms)
#ifndef PID_WINDOW_MS
#define PID_WINDOW_MS 2000UL
#endif

// PID sample time (ms)
#ifndef PID_SAMPLE_MS
#define PID_SAMPLE_MS 200UL
#endif

// PID tunings (initial defaults)
#ifndef PID_KP
#define PID_KP 12.0f
#endif
#ifndef PID_KI
#define PID_KI 0.5f
#endif
#ifndef PID_KD
#define PID_KD 0.0f
#endif

// sTune configuration (can be overridden with -D flags)
#ifndef STUNE_INPUT_SPAN
#define STUNE_INPUT_SPAN 300.0f
#endif
#ifndef STUNE_OUTPUT_SPAN
#define STUNE_OUTPUT_SPAN ((float)PID_WINDOW_MS)
#endif
#ifndef STUNE_OUTPUT_STEP
#define STUNE_OUTPUT_STEP (STUNE_OUTPUT_SPAN / 20.0f)
#endif
#ifndef STUNE_TEST_TIME_SEC
#define STUNE_TEST_TIME_SEC 600UL
#endif
#ifndef STUNE_SETTLE_TIME_SEC
#define STUNE_SETTLE_TIME_SEC 10UL
#endif
#ifndef STUNE_SAMPLES
#define STUNE_SAMPLES 300U
#endif
#ifndef STUNE_TEMP_LIMIT
#define STUNE_TEMP_LIMIT 350.0f
#endif

// Process variables
static float input = 0.0f;
static float output = 0.0f;
static float setpoint = 0.0f;

// Controllers
static QuickPID pid(&input, &output, &setpoint);
static sTune tuner(&input, &output, sTune::ZN_PID, sTune::directIP, sTune::printOFF);

// Autotune state
static bool stune_active = false;
static bool stune_initialized = false;
static uint8_t stune_debounce = 1;

// Time window for SSR
static unsigned long windowStart = 0;

static void stune_configure() {
    tuner.SetControllerAction(sTune::directIP);
    tuner.SetSerialMode(sTune::printOFF);
    tuner.SetTuningMethod(sTune::ZN_PID);
    tuner.Configure(
        STUNE_INPUT_SPAN,
        STUNE_OUTPUT_SPAN,
        0.0f,
        STUNE_OUTPUT_STEP,
        (uint32_t)STUNE_TEST_TIME_SEC,
        (uint32_t)STUNE_SETTLE_TIME_SEC,
        (uint16_t)STUNE_SAMPLES);
    tuner.SetEmergencyStop(STUNE_TEMP_LIMIT);
}

static void stune_begin() {
    stune_active = true;
    stune_initialized = false;
    stune_debounce = 1;
    pid.SetMode(QuickPID::Control::manual);
    output = 0.0f;
    digitalWrite(SSR_PIN, LOW);
}

static void stune_finish_apply(float Kp, float Ki, float Kd) {
    set_var_pid_kp(Kp);
    set_var_pid_ki(Ki);
    set_var_pid_kd(Kd);

    pid.SetTunings(Kp, Ki, Kd);
    pid.SetOutputLimits(0.0f, (float)PID_WINDOW_MS);
    pid.SetSampleTimeUs((uint32_t)PID_SAMPLE_MS * 1000UL);
    pid.SetMode(QuickPID::Control::automatic);

    stune_debounce = 0;
    stune_active = false;
    set_var_toggle_stune(false);
    digitalWrite(SSR_PIN, LOW);
}

void pid_setup() {
    pinMode(SSR_PIN, OUTPUT);
    digitalWrite(SSR_PIN, LOW);

    setpoint = (float)get_var_setpoint_temperature();

    // Use stored tunings if present (>0), else defaults
    float KpS = get_var_pid_kp();
    float KiS = get_var_pid_ki();
    float KdS = get_var_pid_kd();
    if (KpS > 0.0f || KiS > 0.0f || KdS > 0.0f) {
        pid.SetTunings(KpS, KiS, KdS);
    } else {
        pid.SetTunings(PID_KP, PID_KI, PID_KD);
    }
    pid.SetOutputLimits(0.0f, (float)PID_WINDOW_MS);
    pid.SetSampleTimeUs((uint32_t)PID_SAMPLE_MS * 1000UL);
    pid.SetMode(QuickPID::Control::automatic);

    windowStart = millis();
}

static inline bool sensor_valid(float t) {
    return t > -100.0f && isfinite(t);
}

void pid_loop() {
    float pv = get_var_temperature_ma6675();
    if (!sensor_valid(pv)) {
        digitalWrite(SSR_PIN, LOW);
        windowStart = millis();
        return;
    }

    input = pv;
    setpoint = (float)get_var_setpoint_temperature();

    if (setpoint <= 0.0f) {
        digitalWrite(SSR_PIN, LOW);
        windowStart = millis();
        return;
    }

    // Handle sTune autotune if requested
    bool want_autotune = get_var_toggle_stune();
    if (want_autotune && !stune_active) {
        stune_begin();
        stune_configure();
    }

    if (stune_active) {
        // sTune manages SSR via soft PWM on SSR_PIN
        (void)tuner.softPwm(SSR_PIN, input, output, setpoint, STUNE_OUTPUT_SPAN, stune_debounce);
        switch (tuner.Run()) {
        case tuner.sample:
            input = pv;
            break;
        case tuner.tunings: {
            float Kp, Ki, Kd;
            tuner.GetAutoTunings(&Kp, &Ki, &Kd);
            pid.SetProportionalMode(QuickPID::pMode::pOnMeas);
            pid.SetAntiWindupMode(QuickPID::iAwMode::iAwClamp);
            output = STUNE_OUTPUT_STEP;
            stune_finish_apply(Kp, Ki, Kd);
            break;
        }
        case tuner.runPid:
            input = pv;
            pid.Compute();
            break;
        }
        return;
    }

    // Normal QuickPID time-proportional control
    pid.Compute();

    unsigned long now = millis();
    if ((now - windowStart) >= PID_WINDOW_MS) {
        windowStart += PID_WINDOW_MS;
        if ((now - windowStart) >= PID_WINDOW_MS) {
            windowStart = now;
        }
    }

    unsigned long onTime = (unsigned long)output;
    bool on = ((now - windowStart) < onTime);
    digitalWrite(SSR_PIN, on ? HIGH : LOW);
}