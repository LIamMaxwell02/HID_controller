#pragma once
#include <stdint.h>   // [C stdlib]

// Our own class: turns pot movement into USB volume up/down key presses
class hid_media {
    int  lastPct = 0;
    bool first = true;
    int  acc = 0;           // leftover percent not yet worth a step
    int  pendingUp = 0;
    int  pendingDown = 0;
    bool releasing = false;
public:
    void set_volume(int pct);   // call when the pot changes
    void update();              // call every loop pass
};