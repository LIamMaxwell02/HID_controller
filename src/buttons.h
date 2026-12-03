#pragma once
#include <stdint.h>   // [C stdlib]

// Our own class: one debounced push button, active low (other leg to GND)
class button {
    uint8_t  pin = 0;
    bool     stable = false;
    bool     rawLast = false;
    uint32_t changedAt = 0;
public:
    void init(uint8_t gpioPin);
    bool pressed();      // true once per press
};

