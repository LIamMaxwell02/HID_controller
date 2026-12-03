#pragma once
#include <stdint.h>   // [C stdlib] fixed-size types: uint8_t, uint32_t

//OLED pins
constexpr uint8_t PIN_OLED_SDA = 4;
constexpr uint8_t PIN_OLED_SCL = 5;
constexpr uint8_t OLED_ADDR    = 0x3C;
constexpr uint8_t OLED_WIDTH   = 128;
constexpr uint8_t OLED_HEIGHT  = 64;   

constexpr uint32_t SCREEN_TIMEOUT_MS = 10000;   // blank the screen after 10 s with no activity

//pot pins
//constexpr uint8_t  PIN_POT_VOL    = 26;   // GP26 = ADC0
//constexpr uint8_t  ADC_CH_VOL     = 0;    // ADC input number for GP26
//constexpr uint16_t POT_DEADBAND   = 8;    // ignore changes smaller than this (out of 4095)
//constexpr uint8_t  POT_SAMPLES    = 16; // readings averaged per update

// Mute button
constexpr uint8_t  PIN_BTN_MUTE = 13;
constexpr uint32_t DEBOUNCE_MS  = 20;

//pause/play button
constexpr uint8_t  PIN_BTN_PLAY = 10;

// Volume encoder
constexpr uint8_t PIN_ENC_A     = 14;
constexpr uint8_t PIN_ENC_B     = 15;
constexpr int     ENC_STEP_PCT  = 2;   // percent per click at normal speed