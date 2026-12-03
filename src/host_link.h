#pragma once
#include <stdint.h>   // [C stdlib]

// Our own class: talks to the PC script over USB serial
//   Pico -> PC: "V<0-100>\n" pot position, "M\n" mute button pressed
//   PC -> Pico: "H<0-100>\n" real volume, "M<0|1>\n" real mute state
class host_link {
    char buf[16];
    int  len = 0;
    int  hostVol = 0;
    bool hostMuted = false;
    bool changed = false;
public:
    //void send_volume(int pct); //for when pot is used
    void send_volume_step(int delta);   // signed percent change. rotary encoder
    void send_mute_toggle();
    void update();
    bool take_changed();
    int  host_volume() const { return hostVol; }
    bool host_muted() const { return hostMuted; }
};

