#include "volume.h"
#include "config.h"           // our own header (pins, address, size)
#include "hardware/adc.h"     // [Pico SDK: hardware_adc] adc_init, adc_select_input, adc_read

void volume::init() {
    adc_init();                     // [Pico SDK: hardware_adc]
    adc_gpio_init(PIN_POT_VOL);    // [Pico SDK: hardware_adc]
    adc_select_input(ADC_CH_VOL);  // [Pico SDK: hardware_adc]
}

bool volume::update() {
    uint32_t sum = 0;
    for (int i = 0; i < POT_SAMPLES; i++) {
        sum += adc_read();          // [Pico SDK: hardware_adc]
    }
    uint16_t avg = sum / POT_SAMPLES;

    if (avg < POT_DEADBAND) avg = 0;
    if (avg >4095 - POT_DEADBAND) avg = 4095;

    int diff = (int)avg - (int)last_raw;
    if (!first && diff < (int)POT_DEADBAND && diff > -(int)POT_DEADBAND && avg != 0 && avg != 4095) {
        return false;
    }

    first = false;
    last_raw = avg;
    int newPct = (avg * 100)/4095;
    if (newPct ==pct) return false;
    pct = newPct;
    return true;
}