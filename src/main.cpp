#include "pico/stdlib.h"   // [Pico SDK: pico_stdlib]
#include <stdio.h>         // [C stdlib] snprintf
#include "tusb.h"          // [TinyUSB via Pico SDK] tusb_init, tud_task
#include "config.h"
#include "display.h"
#include "encoder.h"       // our own class: volume encoder
#include "buttons.h"
#include "host_link.h"
#include "media_keys.h"

static void draw(display &d, int pct, bool muted) {
    char buf[16];
    snprintf(buf, sizeof(buf), "Vol %d%%", pct);
    d.clear();
    d.text(0, 0, 2, buf);
    d.bar(0, 30, 120, 12, muted ? 0 : pct);
    if (muted) d.text(0, 48, 2, "MUTED");
    d.show();
}

int main() {
    display d;
    encoder volumeEnc;
    button muteBtn;
    button playBtn;
    host_link link;
    media_keys keys;

    bool     overlay = false;
    uint32_t overlayUntil = 0;
    bool     screenOn = true;
    uint32_t lastActivity = to_ms_since_boot(get_absolute_time());

    if (!d.init()) {
        while (true) tight_loop_contents();
    }
    volumeEnc.init(PIN_ENC_A, PIN_ENC_B);
    muteBtn.init(PIN_BTN_MUTE);     // the encoder's push switch
    playBtn.init(PIN_BTN_PLAY);
    draw(d, 0, false);

    tusb_init();

    while (true) {
        tud_task();
        keys.update();
        link.update();

        uint32_t now = to_ms_since_boot(get_absolute_time());
        bool activity = false;

        int step = volumeEnc.read();
        if (step != 0) {
            link.send_volume_step(step);
            activity = true;
        }
        if (muteBtn.pressed()) {
            link.send_mute_toggle();
            activity = true;
        }
        if (playBtn.pressed()) {
            keys.press(CC_PLAY_PAUSE);
            d.clear();
            d.text(0, 10, 2, "Play/Pause");
            d.show();
            overlay = true;
            overlayUntil = now + 1500;
            activity = true;
        }
        if (overlay && now > overlayUntil) {
            overlay = false;
            draw(d, link.host_volume(), link.host_muted());
        }
        if (link.take_changed()) {
            activity = true;
            if (!overlay) draw(d, link.host_volume(), link.host_muted());
        }

        if (activity) {
            lastActivity = now;
            if (!screenOn) { d.power(true); screenOn = true; }
        } else if (screenOn && now - lastActivity > SCREEN_TIMEOUT_MS) {
            d.power(false);
            screenOn = false;
        }
    }
}
