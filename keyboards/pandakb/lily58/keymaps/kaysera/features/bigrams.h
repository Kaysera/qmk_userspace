#pragma once
#include "quantum.h"

// Sequential bigrams: when an opener is pressed, pressing the trigger key outputs the closer instead
typedef struct {
    uint16_t opener;   // First key (e.g., KC_LPRN for '(')
    uint16_t trigger;  // Second key that gets transformed (e.g., KC_K)
    uint16_t closer;   // What it becomes (e.g., KC_RPRN for ')')
} bigram_t;

bool process_bigrams(uint16_t keycode, keyrecord_t *record);
