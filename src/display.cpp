#include "display.h"          // our own header
#include "config.h"           // our own header (pins, address, size)
#include "hardware/i2c.h"     // [Pico SDK: hardware_i2c] i2c_init, i2c0, GPIO_FUNC_I2C
#include "pico/stdlib.h"      // [Pico SDK: pico_stdlib] gpio_* functions
extern "C" {                  // needed because ssd1306.h has no C++ guard
#include "ssd1306.h"          // [pico-ssd1306, in lib/] ssd1306_t and ssd1306_* functions
}

static ssd1306_t disp;        // [pico-ssd1306] struct holding the display state

bool display::init() {
    i2c_init(i2c0, 400000);                          // [Pico SDK: hardware_i2c]
    gpio_set_function(PIN_OLED_SDA, GPIO_FUNC_I2C);  // [Pico SDK: hardware_gpio]
    gpio_set_function(PIN_OLED_SCL, GPIO_FUNC_I2C);  // [Pico SDK: hardware_gpio]
    gpio_pull_up(PIN_OLED_SDA);                      // [Pico SDK: hardware_gpio]
    gpio_pull_up(PIN_OLED_SCL);                      // [Pico SDK: hardware_gpio]

    disp.external_vcc = false;
    if (!ssd1306_init(&disp, OLED_WIDTH, OLED_HEIGHT, OLED_ADDR, i2c0)) { 
        return false;
    }
    clear();
    show();
    return true;
}

void display::clear() {
    ssd1306_clear(&disp);
}

void display::text(int x, int y, int scale, const char *s) {
    ssd1306_draw_string(&disp, x, y, scale, s);   
}

void display::bar(int x, int y, int w, int h, int percent) {
    if (w < 3 || h < 3) return;
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;
    ssd1306_clear_square(&disp, x, y, w, h); 
    ssd1306_draw_empty_square(&disp, x, y, w, h);    
    int fill = (w - 2) * percent / 100;
    if (fill > 0) {
        ssd1306_draw_square(&disp, x + 1, y + 1, fill, h - 2);  
    }
}

void display::show() {
    ssd1306_show(&disp); 
}

void display::power(bool on) {
    if (on) ssd1306_poweron(&disp);    // [pico-ssd1306] panel on
    else    ssd1306_poweroff(&disp);   // [pico-ssd1306] panel off
}
