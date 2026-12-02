
#include "pico/stdlib.h"
#include <stdio.h>
#include "display.h"
#include "volume.h"

static void draw(display &d, int pct) {
    char buf[16];
    snprintf(buf, sizeof(buf), "Vol %d%%", pct);
    d.clear();
    d.text(0, 0, 2, buf);
    d.bar(0, 30, 120, 12, pct);
    d.show();
}

int main() {
    display d;
    volume volumeKnob;

    if (!d.init()) {
        while (true) tight_loop_contents();
    }
    volumeKnob.init();
    volumeKnob.update();
    draw(d, volumeKnob.percent());

    while (true) {
        if (volumeKnob.update()) {
            draw(d, volumeKnob.percent());
        }
    }
}