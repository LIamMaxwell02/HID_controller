#include "host_link.h"   // our own header
#include "tusb.h"        // [TinyUSB via Pico SDK: tinyusb_device] tud_cdc_*
#include <stdio.h>       // [C stdlib] snprintf
#include <stdlib.h>      // [C stdlib] atoi

void host_link::send_volume_step(int delta) {
    if (!tud_cdc_connected()) return;
    char out[12];
    int n = snprintf(out, sizeof(out), "V%+d\n", delta);   // [C stdlib] e.g. "V+2" or "V-4"
    tud_cdc_write(out, n);                                 // [TinyUSB]
    tud_cdc_write_flush();                                 // [TinyUSB]
}

void host_link::send_mute_toggle() {
    if (!tud_cdc_connected()) return;
    tud_cdc_write("M\n", 2);          // [TinyUSB] queue bytes
    tud_cdc_write_flush();            // [TinyUSB] send now
}

void host_link::update() {
    while (tud_cdc_available()) {
        char c = (char)tud_cdc_read_char();
        if (c == '\n' || c == '\r') {
            if (len > 1) {
                buf[len] = 0;
                if (buf[0] == 'H') {
                    int v = atoi(buf + 1);
                    if (v < 0) v = 0;
                    if (v > 100) v = 100;
                    if (v != hostVol) { hostVol = v; changed = true; }
                } else if (buf[0] == 'M') {
                    bool m = atoi(buf + 1) != 0;
                    if (m != hostMuted) { hostMuted = m; changed = true; }
                }
            }
            len = 0;
        } else if (len < (int)sizeof(buf) - 1) {
            buf[len++] = c;
        }
    }
}

bool host_link::take_changed() {
    bool c = changed;
    changed = false;
    return c;
}