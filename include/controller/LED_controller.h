#pragma once

#include "stdint.h"
#include "led_strip.h"

class LED_controller {
    private:
        uint8_t led_gpio;
        uint16_t led_count;
        led_strip_handle_t led_strip;
        uint8_t default_brightness;
    public:
        LED_controller(uint8_t led_gpio, uint32_t led_count);
        void set_default_brightness(uint8_t brightness);
        void set_pixel(uint32_t index, uint8_t r, uint8_t g, uint8_t b, uint8_t brightness_prct = 0);
        void clear_strip();
        void refresh_strip();
};

extern LED_controller *led_controller;