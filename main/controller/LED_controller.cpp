#include "LED_controller.h"
#include "driver/gpio.h"
#include "led_strip.h"
#include <cmath>
#include "simConfig.h"

LED_controller::LED_controller(uint8_t led_gpio, uint32_t led_count) {
    this->led_gpio = led_gpio;
    this->led_count = led_count;
    this->default_brightness = 100;
    
    led_strip_config_t strip_config = {};
    strip_config.strip_gpio_num = led_gpio;
    strip_config.max_leds = led_count;
    strip_config.led_pixel_format = LED_PIXEL_FORMAT;
    strip_config.led_model = LED_MODEL;
    strip_config.flags.invert_out = false;

    led_strip_rmt_config_t rmt_config = {};
    rmt_config.clk_src = RMT_CLK_SRC_DEFAULT;
    rmt_config.resolution_hz = 10 * 1000 * 1000; // 10 MHz
    rmt_config.mem_block_symbols = 64;
    rmt_config.flags.with_dma = false;

    ESP_ERROR_CHECK(
        led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip)
    );

    led_strip_clear(led_strip);
}


void LED_controller::set_default_brightness(uint8_t brightness) {
    this->default_brightness = brightness;
}


void LED_controller::set_pixel(uint32_t index, uint8_t r, uint8_t g, uint8_t b, uint8_t brightness_prct) {
    float brightness = (brightness_prct == 0 ? (float)default_brightness : (float)brightness_prct) / (float)100;

    led_strip_set_pixel(
        led_strip,
        index,
        std::round((float)r * brightness),
        std::round((float)g * brightness),
        std::round((float)b * brightness)
    );
    led_strip_refresh(led_strip);
}

void LED_controller::clear_strip() {
    led_strip_clear(led_strip);
}

void LED_controller::refresh_strip() {
    led_strip_refresh(led_strip);
}