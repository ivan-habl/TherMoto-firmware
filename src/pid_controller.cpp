#include "pid_controller.h"
#include "raw_vars_access.h"
#include "setup.h"
#include "teleplot.h"
#include "vars.h"
#include <Arduino.h>
#include <QuickPID.h>
#include <Ticker.h>
#include <math.h>
#include <sTune.h>

// Thresholds for PID coefficient changes
#define PID_KP_THRESHOLD 0.0001f
#define PID_KI_THRESHOLD 0.0001f
#define PID_KD_THRESHOLD 0.0001f

// Prototypes for added UI vars (kept in vars.c)

// Process variables
static float input = 0.0f;
static float output = 0.0f;
static float setpoint = 0.0f;

// Controllers
static QuickPID pid(&input, &output, &setpoint);
static sTune tuner(&input, &output, sTune::ZN_PID, sTune::directIP, sTune::printALL);

// Tickers for timer-based control
static Ticker pidComputeTimer;
static Ticker pidOutputTimer;

// Autotune state
static bool stune_active = false;
static uint8_t stune_debounce = 1;
static unsigned long stune_start_time_ms = 0;
static int32_t stune_cur_samp = 0;

// Time window for SSR
static unsigned long windowStart = 0;

// Emergency stop state
static unsigned long last_valid_temp_time = 0;
static bool emergency_stop = false;
static uint32_t consecutive_sensor_errors = 0;

// PID Tunings tracking for on-the-fly updates
static float last_kp = -1.0f;
static float last_ki = -1.0f;
static float last_kd = -1.0f;

static inline float clamp_percent(float val) {
    if (!isfinite(val))
        return 0.0f;
    return fminf(100.0f, fmaxf(0.0f, roundf(val * 100.0f) / 100.0f));
}

static void stune_configure() {
    tuner.SetControllerAction(sTune::directIP);
    tuner.SetSerialMode(sTune::printALL);
    tuner.SetTuningMethod(sTune::CohenCoon_PID);
    tuner.Configure(
        STUNE_INPUT_SPAN,
        STUNE_OUTPUT_SPAN_DEF,
        0.0f,
        STUNE_OUTPUT_STEP_DEF,
        (uint32_t)STUNE_TEST_TIME_SEC,
        (uint32_t)STUNE_SETTLE_TIME_SEC,
        (uint16_t)STUNE_SAMPLES);
    tuner.SetEmergencyStop(STUNE_TEMP_LIMIT);
}

static void stune_begin() {
    stune_active = true;
    stune_start_time_ms = millis();
    stune_cur_samp = 0;

    // Initialize UI variables
    set_var_pid_tune_time(0.0f);
    set_var_stune_samples((int32_t)STUNE_SAMPLES);
    set_var_stune_current_sample(0);
    set_var_pid_tune_settle_remain((float)STUNE_SETTLE_TIME_SEC);

    teleplot_set_enabled(false); // Disable Teleplot during autotune
    stune_debounce = 1;
    pid.SetMode(QuickPID::Control::manual);
    output = 0.0f;
    digitalWrite(PIN_SSR, LOW);
    set_var_stune_status(1); // 1 = running
    Serial.println("🔧 Autotune started");
}

static void stune_finish_apply(float Kp, float Ki, float Kd) {
    set_pid_kp_raw(Kp);
    set_pid_ki_raw(Ki);
    set_pid_kd_raw(Kd);

    // Note: Changes to PID coefficients are automatically detected and saved by storage_manager
    // after a short delay (SAVE_DELAY_MS).

    pid.SetTunings(Kp, Ki, Kd);

    // Update tracking variables to avoid redundant update in loop
    last_kp = Kp;
    last_ki = Ki;
    last_kd = Kd;

    pid.SetOutputLimits(0.0f, (float)PID_WINDOW_MS);
    pid.SetSampleTimeUs((uint32_t)PID_SAMPLE_MS * 1000UL);
    pid.SetMode(QuickPID::Control::automatic);

    stune_debounce = 0;
    stune_active = false;
    set_var_toggle_stune(false);

    // Stop heating after successful autotune
    set_var_toggle_heater(false);

    set_var_stune_status(2);    // 2 = completed
    teleplot_set_enabled(true); // Re-enable Teleplot
    digitalWrite(PIN_SSR, LOW);

    Serial.printf("✅ Autotune complete: Kp=%.2f, Ki=%.4f, Kd=%.2f\n", Kp, Ki, Kd);
    Serial.println("ℹ️ Heating turned OFF after autotune");
}

static void stune_abort(const char *reason) {
    Serial.printf("⚠️ Остановка автотюна: %s\n", reason);
    stune_active = false;
    set_var_toggle_stune(false);
    set_var_stune_status(0);    // 0 = idle
    teleplot_set_enabled(true); // Re-enable Teleplot
    pid.SetMode(QuickPID::Control::automatic);
    digitalWrite(PIN_SSR, LOW);
    set_var_pid_out(0);
    set_var_pid_duty_percent(0.0f);
    windowStart = millis();
}

static inline bool sensor_valid(float t);

// Forward declarations for Ticker callbacks
static void IRAM_ATTR onPidCompute();
static void IRAM_ATTR onPidOutput();

void pid_setup() {
    pinMode(PIN_SSR, OUTPUT);
    digitalWrite(PIN_SSR, LOW);

    setpoint = (float)get_var_setpoint_temperature();
    set_var_stune_status(0);

    // Use stored tunings if present and valid, else defaults
    float KpS = get_pid_kp_raw();
    float KiS = get_pid_ki_raw();
    float KdS = get_pid_kd_raw();

    if (isfinite(KpS) && isfinite(KiS) && isfinite(KdS) && (KpS > 0.0f || KiS > 0.0f || KdS > 0.0f)) {
        pid.SetTunings(KpS, KiS, KdS);
        last_kp = KpS;
        last_ki = KiS;
        last_kd = KdS;
        Serial.printf("PID: Using stored tunings - Kp=%.2f, Ki=%.4f, Kd=%.2f\n", KpS, KiS, KdS);
    } else {
        pid.SetTunings(PID_DEFAULT_KP, PID_DEFAULT_KI, PID_DEFAULT_KD);
        last_kp = PID_DEFAULT_KP;
        last_ki = PID_DEFAULT_KI;
        last_kd = PID_DEFAULT_KD;
        set_pid_kp_raw(PID_DEFAULT_KP);
        set_pid_ki_raw(PID_DEFAULT_KI);
        set_pid_kd_raw(PID_DEFAULT_KD);
        Serial.printf("PID: Using default tunings - Kp=%.2f, Ki=%.4f, Kd=%.2f\n", PID_DEFAULT_KP, PID_DEFAULT_KI, PID_DEFAULT_KD);
    }
    pid.SetOutputLimits(0.0f, (float)PID_WINDOW_MS);
    pid.SetSampleTimeUs((uint32_t)PID_SAMPLE_MS * 1000UL);
    pid.SetMode(QuickPID::Control::automatic);

    windowStart = millis();
    last_valid_temp_time = millis();

    // Start timers
    pidComputeTimer.attach_ms(200, onPidCompute); // 5 Hz for calculations
    pidOutputTimer.attach_ms(20, onPidOutput);    // 50 Hz for SSR actuation

    Serial.println("PID Controller: Timer-based control activated (Compute: 200ms, Output: 20ms)");
}

static inline bool sensor_valid(float t) {
    return t > -100.0f && isfinite(t);
}

// ============================================================================
// PID Computation Callback (200ms interval)
// ============================================================================
static void IRAM_ATTR onPidCompute() {
    // Check for emergency reset request from UI
    if (get_var_pid_reset_emergency()) {
        pid_reset_emergency();
        set_var_pid_reset_emergency(false);
    }

    // Check for tuning changes
    float cur_kp = get_pid_kp_raw();
    float cur_ki = get_pid_ki_raw();
    float cur_kd = get_pid_kd_raw();

    bool kp_changed = fabsf(cur_kp - last_kp) > fabsf(last_kp) * PID_KP_THRESHOLD || fabsf(cur_kp - last_kp) > PID_KP_THRESHOLD;
    bool ki_changed = fabsf(cur_ki - last_ki) > fabsf(last_ki) * PID_KI_THRESHOLD || fabsf(cur_ki - last_ki) > PID_KI_THRESHOLD;
    bool kd_changed = fabsf(cur_kd - last_kd) > fabsf(last_kd) * PID_KD_THRESHOLD || fabsf(cur_kd - last_kd) > PID_KD_THRESHOLD;

    if (kp_changed || ki_changed || kd_changed) {
        if (isfinite(cur_kp) && isfinite(cur_ki) && isfinite(cur_kd) && (cur_kp > 0 || cur_ki > 0 || cur_kd > 0)) {
            pid.SetTunings(cur_kp, cur_ki, cur_kd);
            last_kp = cur_kp;
            last_ki = cur_ki;
            last_kd = cur_kd;
            Serial.printf("PID Tunings updated on-the-fly: Kp=%.2f, Ki=%.4f, Kd=%.2f\n", cur_kp, cur_ki, cur_kd);
        }
    }

    float pv = get_var_temperature_ma6675();

    // Check sensor validity
    if (!sensor_valid(pv)) {
        consecutive_sensor_errors++;
        output = 0.0f;
        set_var_pid_out(0);
        set_var_pid_duty_percent(0.0f);
        windowStart = millis();

        // Emergency stop if sensor error persists
        if ((millis() - last_valid_temp_time) > MAX_SENSOR_ERROR_TIME_MS) {
            if (!emergency_stop) {
                emergency_stop = true;
                Serial.printf("🚨 EMERGENCY STOP: Sensor failure > %lu ms (%lu consecutive errors)\n",
                              MAX_SENSOR_ERROR_TIME_MS, consecutive_sensor_errors);
            }
        }
        return;
    }

    // Reset error counter on successful read
    last_valid_temp_time = millis();
    consecutive_sensor_errors = 0;

    input = pv;
    setpoint = (float)get_var_setpoint_temperature();

    // Check for absolute maximum temperature violation
    if (input > ABSOLUTE_MAX_TEMP) {
        if (!emergency_stop) {
            emergency_stop = true;
            output = 0.0f;
            set_var_pid_out(0);
            set_var_pid_duty_percent(0.0f);
            Serial.printf("🚨 EMERGENCY STOP: Temperature %.1f°C exceeds limit %.1f°C\n",
                          input, ABSOLUTE_MAX_TEMP);
        }
    }

    // Keep SSR off during emergency stop
    if (emergency_stop) {
        output = 0.0f;
        set_var_pid_out(0);
        set_var_pid_duty_percent(0.0f);
        return;
    }

    // Handle sTune autotune if requested
    bool want_autotune = get_var_toggle_stune();
    if (want_autotune && !stune_active) {
        // Автоматически включаем нагреватель, если он выключен
        if (!get_var_toggle_heater()) {
            Serial.println("ℹ️ Автотюн: Автоматическое включение нагревателя");
            set_var_toggle_heater(true);
        }

        if (setpoint <= 0.0f) {
            Serial.println("⚠️ Невозможно запустить автотюн: уставка температуры <= 0");
            set_var_toggle_stune(false);
        } else {
            stune_begin();
            stune_configure();
        }
    }

    // Если автотюн активен, проверяем условия для остановки
    if (stune_active) {
        const char *abort_reason = nullptr;

        if (!want_autotune) {
            abort_reason = "переключатель выключен пользователем";
        } else if (!get_var_toggle_heater()) {
            abort_reason = "нагреватель выключен";
        } else if (setpoint <= 0.0f) {
            abort_reason = "уставка температуры <= 0";
        }

        if (abort_reason) {
            stune_abort(abort_reason);
            return;
        }
    } else {
        // Обычный режим - проверяем условия для работы PID
        if (!get_var_toggle_heater()) {
            output = 0.0f;
            set_var_pid_out(0);
            set_var_pid_duty_percent(0.0f);
            pid.Reset();
            windowStart = millis();
            return;
        }

        if (setpoint <= 0.0f) {
            output = 0.0f;
            set_var_pid_out(0);
            set_var_pid_duty_percent(0.0f);
            pid.Reset();
            windowStart = millis();
            return;
        }
    }

    if (stune_active) {
        // sTune manages SSR via soft PWM
        (void)tuner.softPwm(PIN_SSR, input, output, setpoint, STUNE_OUTPUT_SPAN_DEF, stune_debounce);

        float time_since_start = (millis() - stune_start_time_ms) / 1000.0f;
        set_var_pid_tune_time(time_since_start);

        if (output == 0) {
            float remain = (float)STUNE_SETTLE_TIME_SEC - time_since_start;
            if (remain < 0)
                remain = 0;
            set_var_pid_tune_settle_remain(remain);
        } else {
            set_var_pid_tune_settle_remain(0.0f);
        }

        switch (tuner.Run()) {
        case tuner.sample:
            input = pv;
            stune_cur_samp++;
            set_var_stune_current_sample(stune_cur_samp);
            break;
        case tuner.tunings: {
            float Kp, Ki, Kd;
            tuner.GetAutoTunings(&Kp, &Ki, &Kd);
            pid.SetProportionalMode(QuickPID::pMode::pOnMeas);
            pid.SetAntiWindupMode(QuickPID::iAwMode::iAwClamp);
            output = STUNE_OUTPUT_STEP_DEF;
            stune_finish_apply(Kp, Ki, Kd);
            break;
        }
        case tuner.runPid:
            input = pv;
            pid.Compute();
            break;
        }

        // Update UI during autotune
        float duty_percent = (output / (float)STUNE_OUTPUT_SPAN_DEF) * 100.0f;
        set_var_pid_duty_percent(clamp_percent(duty_percent));
        set_var_pid_out(digitalRead(PIN_SSR) ? 255 : 0);

        return;
    }

    // Normal QuickPID time-proportional control
    pid.Compute();

    // Вывод данных в Teleplot для визуализации графиков
    float p_term = pid.GetPterm();
    float i_term = pid.GetIterm();
    float d_term = pid.GetDterm();

    float output_percent = (output / (float)PID_WINDOW_MS) * 100.0f;
    teleplot_update_pid(setpoint, input, output_percent, p_term, i_term, d_term);

    // Update UI variable for SSR duty cycle display (%)
    float duty_percent = (output / (float)PID_WINDOW_MS) * 100.0f;
    set_var_pid_duty_percent(clamp_percent(duty_percent));
}

// ============================================================================
// SSR Output Callback (20ms interval - high-frequency actuation)
// ============================================================================
static void IRAM_ATTR onPidOutput() {
    // Emergency stop overrides everything
    if (emergency_stop) {
        digitalWrite(PIN_SSR, LOW);
        set_var_pid_out(0);
        return;
    }

    // During autotune, sTune controls the pin directly in onPidCompute
    if (stune_active) {
        return;
    }

    // Stateless Soft-PWM using modulo arithmetic
    unsigned long now = millis();
    if ((now - windowStart) >= PID_WINDOW_MS) {
        windowStart += PID_WINDOW_MS;
        if ((now - windowStart) >= PID_WINDOW_MS) {
            windowStart = now;
        }
    }

    unsigned long onTime = (unsigned long)output;
    bool on = ((now - windowStart) < onTime);
    digitalWrite(PIN_SSR, on ? HIGH : LOW);
    set_var_pid_out(on ? 255 : 0);
}

void pid_reset_emergency() {
    // Требовать 5 последовательных чтений безопасной температуры
    static uint8_t safe_readings = 0;
    float current_temp = get_var_temperature_ma6675();

    if (emergency_stop) {
        if (current_temp < (ABSOLUTE_MAX_TEMP - EMERGENCY_HYSTERESIS)) {
            safe_readings++;
            if (safe_readings >= 5) {
                emergency_stop = false;
                consecutive_sensor_errors = 0;
                last_valid_temp_time = millis();
                safe_readings = 0;
                Serial.printf("✓ Emergency stop reset after 5 safe readings (temp: %.1f°C)\n", current_temp);
            }
        } else {
            safe_readings = 0;
            Serial.printf("⚠️ Cannot reset emergency: temperature %.1f°C still too high (must be < %.1f°C)\n",
                          current_temp, ABSOLUTE_MAX_TEMP - EMERGENCY_HYSTERESIS);
        }
    } else {
        safe_readings = 0;
        // Not in emergency, just reset counters
        consecutive_sensor_errors = 0;
        last_valid_temp_time = millis();
        Serial.println("✓ Counters reset (no emergency active)");
    }
}
