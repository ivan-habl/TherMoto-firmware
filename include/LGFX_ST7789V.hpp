#pragma once

#define LGFX_USE_V1
#include "setup.h"
#include <LovyanGFX.hpp>

class LGFX_ST7789V : public lgfx::LGFX_Device {
    lgfx::Panel_ST7789 _panel_instance;
    lgfx::Bus_SPI _bus_instance;
    lgfx::Light_PWM _light_instance;

  public:
    LGFX_ST7789V(void) {
        {
            auto cfg = _bus_instance.config();
            cfg.spi_host = LGFX_SPI_HOST;
            cfg.spi_mode = LGFX_SPI_MODE;
            cfg.freq_write = LGFX_WRITE_FREQ;
            cfg.freq_read = LGFX_READ_FREQ;
            cfg.spi_3wire = LGFX_SPI_3WIRE;
            cfg.use_lock = LGFX_USE_LOCK;
            cfg.dma_channel = LGFX_DMA_CHANNEL;
            cfg.pin_sclk = PIN_LCD_SCLK;
            cfg.pin_mosi = PIN_LCD_MOSI;
            cfg.pin_miso = PIN_LCD_MISO;
            cfg.pin_dc = PIN_LCD_DC;
            _bus_instance.config(cfg);
            _panel_instance.setBus(&_bus_instance);
        }

        {
            auto cfg = _panel_instance.config();
            cfg.pin_cs = PIN_LCD_CS;
            cfg.pin_rst = PIN_LCD_RST;
            cfg.pin_busy = -1;
            cfg.panel_width = LCD_WIDTH;
            cfg.panel_height = LCD_HEIGHT;
            cfg.offset_x = LCD_OFFSET_X;
            cfg.offset_y = LCD_OFFSET_Y;
            cfg.offset_rotation = LCD_ROTATION;
            cfg.dummy_read_pixel = 8;
            cfg.dummy_read_bits = 1;
            cfg.readable = true;
            cfg.invert = false;
            cfg.rgb_order = false;
            cfg.dlen_16bit = false;
            cfg.bus_shared = true;

            _panel_instance.config(cfg);
        }

        {
            auto cfg = _light_instance.config();
            cfg.pin_bl = PIN_LCD_BL;
            cfg.invert = LCD_BL_INVERT;
            cfg.freq = LCD_BL_FREQ;
            cfg.pwm_channel = LCD_PWM_CHANNEL;
            _light_instance.config(cfg);
            _panel_instance.setLight(&_light_instance);
        }

        setPanel(&_panel_instance);
    }
};
