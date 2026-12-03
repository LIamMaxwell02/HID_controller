#pragma once
#include <stdint.h>   // [C stdlib] fixed-size types: uint8_t, uint32_t

constexpr uint16_t CC_PLAY_PAUSE = 0x00CD;
constexpr uint16_t CC_NEXT       = 0x00B5;
constexpr uint16_t CC_PREV       = 0x00B6;

class media_keys {
    uint16_t queue[8];
    uint8_t count = 0;
    bool releasing = false;

public:
    void press(uint16_t usage); 
    //may need to change to update on release instread of on press. pending testing
    void update();
};
