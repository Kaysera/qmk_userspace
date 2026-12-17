#include "custom_tap_dance.h"
#include "kaysera.h"
#include "quantum/process_keycode/process_tap_dance.h"
#include "quantum/keymap_introspection.h"

// Note: TD(...) macros are used in keymap.c LAYOUT, and the enum is in kaysera.h
// The logic here handles the custom behavior.

void tap_dance_tap_hold_finished(tap_dance_state_t *state, void *user_data) {
    tap_dance_tap_hold_t *tap_hold = (tap_dance_tap_hold_t *)user_data;

    if (state->pressed) {
        if (state->count == 1
#ifndef PERMISSIVE_HOLD
            && !state->interrupted
#endif
        ) {
            // If Shift is pressed, send tap key (letter) - will be capitalized
            // Use state->weak_mods to check for Shift state captured at start of dance
            if ((state->weak_mods | get_mods()) & MOD_MASK_SHIFT) {
                register_code16(tap_hold->tap);
                tap_hold->held = tap_hold->tap;
            } else {
                // Normal: hold sends Ctrl+letter
                register_code16(tap_hold->hold);
                tap_hold->held = tap_hold->hold;
            }
        } else {
            register_code16(tap_hold->tap);
            tap_hold->held = tap_hold->tap;
        }
    }
}

void tap_dance_tap_hold_reset(tap_dance_state_t *state, void *user_data) {
    tap_dance_tap_hold_t *tap_hold = (tap_dance_tap_hold_t *)user_data;

    if (tap_hold->held) {
        unregister_code16(tap_hold->held);
        tap_hold->held = 0;
    }
}

bool process_custom_tap_dance(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // These cases must match the TDs defined in the enum in kaysera.h
        case TD(TD_C):
        case TD(TD_T):
        case TD(TD_R):
        case TD(TD_N):
        case TD(TD_Z):
        case TD(TD_V):
        case TD(TD_F):
        case TD(TD_L): {
            tap_dance_action_t *action = tap_dance_get(QK_TAP_DANCE_GET_INDEX(keycode));
            tap_dance_tap_hold_t *tap_hold = (tap_dance_tap_hold_t *)action->user_data;
            tap_dance_state_t *state = tap_dance_get_state(QK_TAP_DANCE_GET_INDEX(keycode));

            // If Shift is held when tapping, send Shift+letter instead of just letter
            if (record->tap.count && record->event.pressed) {
                // Check weak_mods if state exists, otherwise fall back to get_mods()
                uint8_t effective_mods = get_mods();
                if (state) {
                    effective_mods |= state->weak_mods;
                }
                
                if (effective_mods & MOD_MASK_SHIFT) {
                    tap_code16(LSFT(tap_hold->tap));
                    return false;
                }
            }
            
            // Note: The original code had a block here checking !record->event.pressed && state != NULL...
            // But tap_dance_action handles the hold. 
            // The original code was:
            /*
                tap_dance_state_t *state = tap_dance_get_state(QK_TAP_DANCE_GET_INDEX(keycode));
                if (!record->event.pressed && state != NULL && state->count && !state->finished) {
                    tap_code16(tap_hold->tap);
                }
            */
            // This looks like a fix for some edge case or just standard TD processing?
            // Actually, for custom tap dance, usually the `finished` and `reset` functions handle everything.
            // The code in `process_record_user` was:
            /*
                case TD(TD_C): ...
                // ... setup ...
                if (record->tap.count && record->event.pressed) { ... return false; }
                
                tap_dance_state_t *state = tap_dance_get_state(QK_TAP_DANCE_GET_INDEX(keycode));
                if (!record->event.pressed && state != NULL && state->count && !state->finished) {
                    tap_code16(tap_hold->tap);
                }
            */
            // I will preserve it.
            
            if (!record->event.pressed && state != NULL && state->count && !state->finished) {
                tap_code16(tap_hold->tap);
            }
            break;
        }
    }
    return true;
}
