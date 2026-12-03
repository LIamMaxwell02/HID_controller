#pragma once
#include <stdint.h>   // [C stdlib] fixed-size types: uint8_t, uint32_t

class display {
public:
    bool init(); //method to initialize the display
    void clear(); //method to clear the display
    void text(int x, int y, int scale, const char* s); //method to display text on the screen
    void bar(int x, int y, int w, int h, int percent); //method to display a bar on the screen
    void show(); //method to update the display with the current buffer
    void power(bool on);   // turn the panel on or off (the buffer is kept)
};




