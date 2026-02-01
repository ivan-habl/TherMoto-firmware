#pragma once

#include <Arduino.h>

// ==========================================
// System Configuration
// ==========================================
#define SERIAL_BAUD_RATE 115200
#define WDT_TIMEOUT_MS 10000

// ==========================================
// Display Configuration (LGFX ST7789V)
// ==========================================
// SPI Settings
#define LGFX_SPI_HOST SPI2_HOST
#define LGFX_SPI_MODE 0
#define LGFX_WRITE_FREQ 40000000
#define LGFX_READ_FREQ 16000000
#define LGFX_SPI_3WIRE true
#define LGFX_USE_LOCK true
#define LGFX_DMA_CHANNEL SPI_DMA_CH_AUTO

// Display Pins
#define PIN_LCD_SCLK 2
#define PIN_LCD_MOSI 3
#define PIN_LCD_MISO -1
#define PIN_LCD_DC 6
#define PIN_LCD_CS 7
#define PIN_LCD_RST 10

// Backlight Settings
#define PIN_LCD_BL 11
#define LCD_BL_INVERT false
#define LCD_BL_FREQ 44100
#define LCD_PWM_CHANNEL 7

// Panel Settings
#define LCD_WIDTH 240
#define LCD_HEIGHT 320
#define LCD_OFFSET_X 0
#define LCD_OFFSET_Y 0
#define LCD_ROTATION 3

// ==========================================
// Encoder Configuration
// ==========================================
#define PIN_ENC_A 18
#define PIN_ENC_B 19
#define PIN_ENC_SW 12
#define ENC_SENSITIVITY_DEFAULT 1

// ==========================================
// Temperature Sensor Configuration (MAX6675)
// ==========================================
#define PIN_MAX6675_SCK 5
#define PIN_MAX6675_CS 4
#define PIN_MAX6675_SO 0

// ==========================================
// Heater Control Configuration (SSR / PID)
// ==========================================
#define PIN_SSR 1

// PID Defaults
#define PID_WINDOW_MS 2000UL
#define PID_SAMPLE_MS 200UL
#define PID_DEFAULT_KP 12.0f
#define PID_DEFAULT_KI 0.5f
#define PID_DEFAULT_KD 0.0f

// Safety Limits
#define MAX_SENSOR_ERROR_TIME_MS 5000UL
#define ABSOLUTE_MAX_TEMP 380.0f
#define EMERGENCY_HYSTERESIS 10.0f

// sTune Defaults
#define STUNE_INPUT_SPAN 200.0f
// Note: STUNE_OUTPUT_SPAN depends on PID_WINDOW_MS, so we define it as expression or update where used
#define STUNE_OUTPUT_SPAN_DEF ((float)PID_WINDOW_MS)
#define STUNE_OUTPUT_STEP_DEF STUNE_OUTPUT_SPAN_DEF
#define STUNE_TEST_TIME_SEC 600UL
#define STUNE_SETTLE_TIME_SEC 10UL
#define STUNE_SAMPLES 300U
#define STUNE_TEMP_LIMIT 350.0f
