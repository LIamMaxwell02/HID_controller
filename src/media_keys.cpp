#include "media_keys.h"
#include "tusb.h"        // [TinyUSB via Pico SDK: tinyusb_device] tud_hid_report

extern "C" {
    uint16_t tud_hid_get_report_cb(uint8_t, uint8_t, hid_report_type_t, uint8_t *, uint16_t) { return 0; }
    void tud_hid_set_report_cb(uint8_t, uint8_t, hid_report_type_t, uint8_t const *, uint16_t) {}
    }

void media_keys::press(uint16_t usage) {
    if (count < 8) {
        queue[count++] = usage;
    }
}

void media_keys::update(){
    if (!tud_hid_ready()) return;

    if (releasing) {
        uint16_t none = 0;
        tud_hid_report(1, &none, sizeof(none));
        releasing = false;
    } else if (count > 0) {
        tud_hid_report(1, &queue[0], sizeof(uint16_t));
        for (uint8_t i = 1; i < count; i++) queue[i - 1] = queue[i];
        count--;
        releasing = true;   
    }
}