#pragma once
#include <stdint.h>   // [C stdlib] fixed-size types: uint8_t, uint32_t

class volume {
    uint16_t last_raw =0;
    int pct = 0;
    bool first = true;
public:
    void init();
    bool update();
    int percent() const { return pct; }
};
