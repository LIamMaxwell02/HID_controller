#pragma once
#include <stdint.h>   // [C stdlib]

// Our own class: decodes a quadrature rotary encoder
// read() returns a signed percent step (0 if no full click happened)
class encoder {
    uint8_t  pinA = 0, pinB = 0;
    uint8_t  state = 0;
    uint32_t lastStepMs = 0;
public:
    void init(uint8_t a, uint8_t b);
    int  read();
};