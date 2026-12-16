#pragma once
#include <cstdint>

constexpr int LOW = 0, HIGH = 1, OUTPUT = 1;
constexpr int A0 = 14, A1 = 15, A2 = 16, A3 = 17, A4 = 18, LED_BUILTIN = 13;
uint32_t millis();
void delay(uint32_t ms);
void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t value);
