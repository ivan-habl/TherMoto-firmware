#include "pid_controller.h"
#include "raw_vars_access.h"
#include "setup.h"
#include "teleplot.h"
#include "vars.h"
#include <Arduino.h>
#include <Preferences.h>
#include <QuickPID.h>
#include <math.h>
#include <sTune.h>

// Prototypes for added UI vars (kept in vars.c)

// Process variables
static float input = 0.0f;
static float output = 0.0f;
static float setpoint = 0.0f;

// Controllers
static QuickPID pid(&input, &output, &setpoint);
static sTune tuner(&input, &output, sTune::ZN_PID, sTune::directIP, sTune::printALL);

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

// Preferences storage for PID coefficients
static Preferences prefs;

// Function to save PID coefficients to NVS
static void save_pid_coefficients() {
    prefs.begin("pid", false);
    prefs.putFloat("kp", get_pid_kp_raw());
    prefs.putFloat("ki", get_pid_ki_raw());
    prefs.putFloat("kd", get_pid_kd_raw());
    prefs.end();
    Serial.println("✓ PID coefficients saved to NVS");
}

// Function to load PID coefficients from NVS
static void load_pid_coefficients() {
    prefs.begin("pid", true); // read-only
    float kp = prefs.getFloat("kp", 0.0f);
    float ki = prefs.getFloat("ki", 0.0f);
    float kd = prefs.getFloat("kd", 0.0f);
    prefs.end();

    // Validate loaded values - must be finite and at least one > 0
    bool valid = isfinite(kp) && isfinite(ki) && isfinite(kd) && (kp > 0.0f || ki > 0.0f || kd > 0.0f);

    if (valid) {
        set_pid_kp_raw(kp);
        set_pid_ki_raw(ki);
        set_pid_kd_raw(kd);
        Serial.printf("✓ PID coefficients loaded from NVS: Kp=%.2f, Ki=%.4f, Kd=%.2f\n", kp, ki, kd);
    } else {
        if (!isfinite(kp) || !isfinite(ki) || !isfinite(kd)) {
            Serial.println("⚠️ Invalid PID coefficients in NVS (nan/inf detected), clearing and using defaults");
            // Clear corrupted values
            prefs.begin("pid", false);
            prefs.clear();
            prefs.end();
        } else {
            Serial.println("ℹ️ No saved PID coefficients in NVS, using defaults");
        }
        // Set defaults
        set_pid_kp_raw(PID_DEFAULT_KP);
        set_pid_ki_raw(PID_DEFAULT_KI);
        set_pid_kd_raw(PID_DEFAULT_KD);
    }
}

static void stune_configure() {
    tuner.SetControllerAction(sTune::directIP);
    tuner.SetSerialMode(sTune::printALL);
    tuner.SetTuningMethod(sTune::ZN_PID);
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

    // Save to NVS for persistence across reboots
    save_pid_coefficients();

    pid.SetTunings(Kp, Ki, Kd);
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

void pid_setup() {
    pinMode(PIN_SSR, OUTPUT);
    digitalWrite(PIN_SSR, LOW);

    setpoint = (float)get_var_setpoint_temperature();
    set_var_stune_status(0); // 0 = idle/off

    // Load PID coefficients from NVS
    load_pid_coefficients();

    // Use stored tunings if present and valid, else defaults
    float KpS = get_pid_kp_raw();
    float KiS = get_pid_ki_raw();
    float KdS = get_pid_kd_raw();

    // Validate tunings before use
    if (isfinite(KpS) && isfinite(KiS) && isfinite(KdS) && (KpS > 0.0f || KiS > 0.0f || KdS > 0.0f)) {
        pid.SetTunings(KpS, KiS, KdS);
        Serial.printf("PID: Using stored tunings - Kp=%.2f, Ki=%.4f, Kd=%.2f\n", KpS, KiS, KdS);
    } else {
        pid.SetTunings(PID_DEFAULT_KP, PID_DEFAULT_KI, PID_DEFAULT_KD);
        Serial.printf("PID: Using default tunings - Kp=%.2f, Ki=%.4f, Kd=%.2f\n", PID_DEFAULT_KP, PID_DEFAULT_KI, PID_DEFAULT_KD);
    }
    pid.SetOutputLimits(0.0f, (float)PID_WINDOW_MS);
    pid.SetSampleTimeUs((uint32_t)PID_SAMPLE_MS * 1000UL);
    pid.SetMode(QuickPID::Control::automatic);

    windowStart = millis();
    last_valid_temp_time = millis();
}

static inline bool sensor_valid(float t) {
    return t > -100.0f && isfinite(t);
}

void pid_reset_emergency() {
    float current_temp = get_var_temperature_ma6675();

    // Only allow reset if temperature is safe (below limit with hysteresis)
    if (emergency_stop && current_temp < (ABSOLUTE_MAX_TEMP - EMERGENCY_HYSTERESIS)) {
        emergency_stop = false;
        consecutive_sensor_errors = 0;
        last_valid_temp_time = millis();
        Serial.printf("✓ Emergency stop reset (temp: %.1f°C < safe threshold: %.1f°C)\n",
                      current_temp, ABSOLUTE_MAX_TEMP - EMERGENCY_HYSTERESIS);
    } else if (emergency_stop) {
        Serial.printf("⚠️ Cannot reset emergency: temperature %.1f°C still too high (must be < %.1f°C)\n",
                      current_temp, ABSOLUTE_MAX_TEMP - EMERGENCY_HYSTERESIS);
    } else {
        // Not in emergency, just reset counters
        consecutive_sensor_errors = 0;
        last_valid_temp_time = millis();
        Serial.println("✓ Counters reset (no emergency active)");
    }
}

void pid_loop() {
    float pv = get_var_temperature_ma6675();

    // Check sensor validity
    if (!sensor_valid(pv)) {
        consecutive_sensor_errors++;

        // Immediate shutdown
        digitalWrite(PIN_SSR, LOW);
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
            digitalWrite(PIN_SSR, LOW);
            set_var_pid_out(0);
            set_var_pid_duty_percent(0.0f);
            Serial.printf("🚨 EMERGENCY STOP: Temperature %.1f°C exceeds limit %.1f°C\n",
                          input, ABSOLUTE_MAX_TEMP);
        }
    }

    // Keep SSR off during emergency stop
    if (emergency_stop) {
        digitalWrite(PIN_SSR, LOW);
        set_var_pid_out(0);
        set_var_pid_duty_percent(0.0f);
        // Emergency stop can only be reset manually via pid_reset_emergency()
        return;
    }

    // Handle sTune autotune if requested (проверяем ПЕРЕД другими условиями!)
    bool want_autotune = get_var_toggle_stune();
    if (want_autotune && !stune_active) {
        // Автоматически включаем нагреватель, если он выключен, для запуска "на холодную"
        if (!get_var_toggle_heater()) {
            Serial.println("ℹ️ Автотюн: Автоматическое включение нагревателя");
            set_var_toggle_heater(true);
        }

        // Проверяем остальные условия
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
        // Проверка: пользователь вручную выключил переключатель автотюна
        if (!want_autotune) {
            Serial.println("⚠️ Остановка автотюна: переключатель выключен пользователем");
            stune_active = false;
            set_var_toggle_stune(false);
            set_var_stune_status(0);    // 0 = idle
            teleplot_set_enabled(true); // Re-enable Teleplot
            pid.SetMode(QuickPID::Control::automatic);
            digitalWrite(PIN_SSR, LOW);
            set_var_pid_out(0);
            set_var_pid_duty_percent(0.0f);
            windowStart = millis();
            return;
        }
        if (!get_var_toggle_heater()) {
            Serial.println("⚠️ Остановка автотюна: нагреватель выключен");
            stune_active = false;
            set_var_toggle_stune(false);
            set_var_stune_status(0);    // 0 = idle
            teleplot_set_enabled(true); // Re-enable Teleplot
            pid.SetMode(QuickPID::Control::automatic);
            digitalWrite(PIN_SSR, LOW);
            set_var_pid_out(0);
            set_var_pid_duty_percent(0.0f);
            windowStart = millis();
            return;
        }
        if (setpoint <= 0.0f) {
            Serial.println("⚠️ Остановка автотюна: уставка температуры <= 0");
            stune_active = false;
            set_var_toggle_stune(false);
            set_var_stune_status(0);    // 0 = idle
            teleplot_set_enabled(true); // Re-enable Teleplot
            pid.SetMode(QuickPID::Control::automatic);
            digitalWrite(PIN_SSR, LOW);
            set_var_pid_out(0);
            set_var_pid_duty_percent(0.0f);
            windowStart = millis();
            return;
        }
    } else {
        // Обычный режим - проверяем условия для работы PID
        if (!get_var_toggle_heater()) {
            digitalWrite(PIN_SSR, LOW);
            set_var_pid_out(0);
            set_var_pid_duty_percent(0.0f);
            output = 0.0f;
            pid.Reset(); // Reset PID integral and derivative terms
            windowStart = millis();
            return;
        }

        if (setpoint <= 0.0f) {
            digitalWrite(PIN_SSR, LOW);
            set_var_pid_out(0);
            set_var_pid_duty_percent(0.0f);
            output = 0.0f;
            pid.Reset(); // Reset PID integral and derivative terms
            windowStart = millis();
            return;
        }
    }

    if (stune_active) {
        // sTune manages SSR via soft PWM on PIN_SSR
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

        // Update UI during autotune (no telemetry to reduce noise)
        // Show calculated percent as output/STUNE_OUTPUT_SPAN_DEF*100 with rounding to 2 decimals
        float duty_percent = (output / (float)STUNE_OUTPUT_SPAN_DEF) * 100.0f;
        if (!isfinite(duty_percent))
            duty_percent = 0.0f;
        float duty_percent_rounded = roundf(duty_percent * 100.0f) / 100.0f;
        if (duty_percent_rounded < 0.0f)
            duty_percent_rounded = 0.0f;
        else if (duty_percent_rounded > 100.0f)
            duty_percent_rounded = 100.0f;
        set_var_pid_duty_percent(duty_percent_rounded);
        set_var_pid_out(digitalRead(PIN_SSR) ? 255 : 0);

        return;
    }

    // Normal QuickPID time-proportional control

    // ВАЖНО: сначала вычисляем PID, затем получаем термы!
    pid.Compute();

    // Вывод данных в Teleplot для визуализации графиков
    // QuickPID предоставляет методы для получения отдельных составляющих
    float p_term = pid.GetPterm();
    float i_term = pid.GetIterm();
    float d_term = pid.GetDterm();

    // Конвертируем output в проценты для наглядности
    float output_percent = (output / (float)PID_WINDOW_MS) * 100.0f;

    teleplot_update_pid(setpoint, input, output_percent, p_term, i_term, d_term);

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

    // Update UI variable for SSR duty cycle display (%)
    float duty_percent = (output / (float)PID_WINDOW_MS) * 100.0f;
    if (!isfinite(duty_percent))
        duty_percent = 0.0f;
    // Round to 2 decimal places and clamp to [0, 100] to keep UI width stable
    float duty_percent_rounded = roundf(duty_percent * 100.0f) / 100.0f;
    if (duty_percent_rounded < 0.0f)
        duty_percent_rounded = 0.0f;
    else if (duty_percent_rounded > 100.0f)
        duty_percent_rounded = 100.0f;
    set_var_pid_duty_percent(duty_percent_rounded);
    set_var_pid_out(digitalRead(PIN_SSR) ? 255 : 0);
}
