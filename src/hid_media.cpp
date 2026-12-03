#include "encoder.h"       // our own header
#include "config.h"        // our own header (ENC_STEP_PCT)
#include "pico/stdlib.h"   // [Pico SDK: pico_stdlib] gpio_*, to_ms_since_boot, get_absolute_time

// State-table decoder: ignores contact bounce, one result per full click
enum : uint8_t {
    R_START = 0x0, R_CW_FINAL, R_CW_BEGIN, R_CW_NEXT,
    R_CCW_BEGIN, R_CCW_FINAL, R_CCW_NEXT,
    DIR_CW = 0x10, DIR_CCW = 0x20
};

static const uint8_t ttable[7][4] = {
    /* R_START     */ {R_START,    R_CW_BEGIN,  R_CCW_BEGIN, R_START},
    /* R_CW_FINAL  */ {R_CW_NEXT,  R_START,     R_CW_FINAL,  R_START | DIR_CW},
    /* R_CW_BEGIN  */ {R_CW_NEXT,  R_CW_BEGIN,  R_START,     R_START},
    /* R_CW_NEXT   */ {R_CW_NEXT,  R_CW_BEGIN,  R_CW_FINAL,  R_START},
    /* R_CCW_BEGIN */ {R_CCW_NEXT, R_START,     R_CCW_BEGIN, R_START},
    /* R_CCW_FINAL */ {R_CCW_NEXT, R_CCW_FINAL, R_START,     R_START | DIR_CCW},
    /* R_CCW_NEXT  */ {R_CCW_NEXT, R_CCW_FINAL, R_CCW_BEGIN, R_START},
};

void encoder::init(uint8_t a, uint8_t b) {
    pinA = a; pinB = b;
    gpio_init(pinA); gpio_set_dir(pinA, GPIO_IN); gpio_pull_up(pinA);   // [Pico SDK: hardware_gpio]
    gpio_init(pinB); gpio_set_dir(pinB, GPIO_IN); gpio_pull_up(pinB);
}

int encoder::read() {
    uint8_t pins = (gpio_get(pinB) << 1) | gpio_get(pinA);   // [Pico SDK: hardware_gpio]
    state = ttable[state & 0x0f][pins];
    uint8_t dir = state & 0x30;
    if (!dir) return 0;

    // acceleration: faster turns send bigger steps
    uint32_t now = to_ms_since_boot(get_absolute_time());    // [Pico SDK: pico_time]
    uint32_t dt = now - lastStepMs;
    lastStepMs = now;
    int mult = (dt < 25) ? 4 : (dt < 60) ? 2 : 1;

    int step = ENC_STEP_PCT * mult;
    return (dir == DIR_CW) ? step : -step;
}