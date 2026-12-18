#pragma once
// Host stand-in: Arduino.h for the game's headers.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
uint32_t micros();
uint32_t millis();
inline void delay(uint32_t) {}
#define PROGMEM
