#include "buttons.h"        // our own header
#include "config.h"        // our own header (DEBOUNCE_MS)
#include "pico/stdlib.h"   // [Pico SDK: pico_stdlib] gpio_*, to_ms_since_boot, get_absolute_time

void button::init(uint8_t gpioPin) {
    pin = gpioPin;
    gpio_init(pin);              // [Pico SDK: hardware_gpio]
    gpio_set_dir(pin, GPIO_IN);  // [Pico SDK: hardware_gpio]
    gpio_pull_up(pin);           // [Pico SDK: hardware_gpio] pressed = low
}

bool button::pressed() {
    uint32_t now = to_ms_since_boot(get_absolute_time());   // [Pico SDK: pico_time]
    bool raw = !gpio_get(pin);                               // [Pico SDK: hardware_gpio]
    if (raw != rawLast) { rawLast = raw; changedAt = now; }
    if (now - changedAt > DEBOUNCE_MS && raw != stable) {
        stable = raw;
        return raw;              // report only the press, not the release
    }
    return false;
}