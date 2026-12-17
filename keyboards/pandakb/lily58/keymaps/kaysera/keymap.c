#include QMK_KEYBOARD_H
#include "kaysera.h"
#include "process_tap_dance.h"
#include "quantum/quantum.h"
#include "quantum/keymap_introspection.h"
#include "features/bigrams.h"
#include "features/custom_tap_dance.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_QWERTY] = LAYOUT(
        TD(TD_ESC_GAMING),  KC_1,       KC_2,       KC_3,       KC_4,        KC_5,                              KC_6,       KC_7,       KC_8,       KC_9,       KC_0,       KC_MINS,
        KC_TAB,             KC_Q,       KC_W,       KC_E,       KC_R,        KC_T,                              KC_Y,       KC_U,       KC_I,       KC_O,       KC_P,       KC_ESC,
        KC_LCTL,            KC_A,       KC_S,       KC_D,       KC_F,        KC_G,                              KC_H,       KC_J,       KC_K,       KC_L,       KC_SCLN,    KC_QUOT,
        KC_LSFT,            KC_Z,       KC_X,       KC_C,       KC_V,        KC_B,       MS_BTN1, KC_MPLY,      KC_N,       KC_M,       KC_COMM,    KC_DOT,     KC_SLSH,    KC_RSFT,
                                  KC_LGUI, KC_LALT, ONESHOT_LEFT, LEFT_THUMB_BACK,                              RIGHT_THUMB_SPACE, ONESHOT_RIGHT, KC_ENT, KC_RGUI
    ),

    // Hyprland workspace layer: Ctrl+Alt+Gui+number switches workspace,
    // Ctrl+Alt+Gui+Shift+number moves window.
    [_NAVLAYER] = LAYOUT(
        KC_NO,      LCAG(LSFT(KC_1)), LCAG(LSFT(KC_2)), LCAG(LSFT(KC_3)), LCAG(LSFT(KC_4)), LCAG(LSFT(KC_5)), KC_NO, KC_NO, KC_PGUP, KC_NO, KC_NO, KC_NO,
        KC_NO,      KC_CLEAR_FIELD,   LCAG(KC_7),       LCAG(KC_8),       LCAG(KC_9),       KC_NO,            KC_NO,     SELWBAK,  KC_UP,      SELWORD,  KC_NO,  KC_NO,
        KC_TRNS,    LCAG(KC_SPC),     LCAG(KC_1),       LCAG(KC_2),       LCAG(KC_3),       LCAG(KC_ENT),     KC_HOME,   KC_LEFT,        KC_DOWN,    KC_RGHT,        KC_END, KC_NO,
        KC_TRNS,    KC_NO,            LCAG(KC_4),       LCAG(KC_5),       LCAG(KC_6),       KC_NO, KC_NO, KC_NO, KC_NO,     LSG(KC_M),      KC_PGDN,    KC_NO,          KC_NO,  KC_TRNS,
                    KC_TRNS, KC_TRNS,  KC_TRNS, KC_NO,                                               KC_NO, KC_NO, KC_TRNS, KC_TRNS
    ),

    [_SUPERLAYER] = LAYOUT(
        KC_NO,      LGUI(KC_1),     LGUI(KC_2),     LGUI(KC_3),     LGUI(KC_4),     LGUI(KC_5),                 LGUI(KC_6),     LGUI(KC_7),     LGUI(KC_8),     LGUI(KC_9),     LGUI(KC_0),     KC_NO,
        KC_NO,      LGUI(KC_Q),     LGUI(KC_W),     LGUI(KC_E),     LGUI(KC_R),     LGUI(KC_T),                 LGUI(KC_Y),     LGUI(KC_U),     LGUI(KC_I),     LGUI(KC_O),     LGUI(KC_P),     KC_NO,
        KC_TRNS,    LGUI(KC_A),     LGUI(KC_S),     LGUI(KC_D),     LGUI(KC_F),     LGUI(KC_G),                 LGUI(KC_H),     LGUI(KC_J),     LGUI(KC_K),     LGUI(KC_L),     LGUI(KC_SCLN),  KC_NO,
        KC_TRNS,    LGUI(KC_Z),     LGUI(KC_X),     LGUI(KC_C),     LGUI(KC_V),     LGUI(KC_B), KC_NO, KC_NO,   LGUI(KC_N),     LGUI(KC_M),     LGUI(KC_COMM),  LGUI(KC_DOT),   LGUI(KC_SLSH),  KC_TRNS,
                    KC_TRNS, KC_TRNS, KC_TRNS, KC_NO,                                                                 KC_NO, KC_NO, KC_TRNS, KC_TRNS
    ),

    [_CTRLLAYER] = LAYOUT(
        KC_NO,      LCTL(KC_1),     LCTL(KC_2),     LCTL(KC_3),     LCTL(KC_4),     LCTL(KC_5),                 LCTL(KC_6),     LCTL(KC_7),     LCTL(KC_8),     LCTL(KC_9),     LCTL(KC_0),     KC_NO,
        KC_NO,      LCTL(KC_Q),     LCTL(KC_W),     LCTL(KC_E),     LCTL(KC_R),     LCTL(KC_T),                 LCTL(KC_Y),     LCTL(KC_U),     LCTL(KC_I),     LCTL(KC_O),     LCTL(KC_P),     KC_NO,
        KC_TRNS,    LCTL(KC_A),     LCTL(KC_S),     LCTL(KC_D),     LCTL(KC_F),     LCTL(KC_G),                 LCTL(KC_H),     LCTL(KC_J),     LCTL(KC_K),     LCTL(KC_L),     LCTL(KC_SCLN),  KC_NO,
        KC_TRNS,    LCTL(KC_Z),     LCTL(KC_X),     LCTL(KC_C),     LCTL(KC_V),     LCTL(KC_B), KC_NO, KC_NO,   LCTL(KC_N),     LCTL(KC_M),     LCTL(KC_COMM),  LCTL(KC_DOT),   LCTL(KC_SLSH),  KC_TRNS,
                    KC_TRNS, KC_TRNS, KC_TRNS, KC_NO,                                                                 KC_NO, KC_NO, KC_TRNS, KC_TRNS
    ),

    [_SYMLAYERLEFT] = LAYOUT(
        KC_NO,          KC_F1,      KC_F2,          KC_F3,          KC_F4,          KC_F5,                       KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        LSFT(KC_TAB),   GRV_LIT,    KC_NUBS,        LSFT(KC_NUBS),  KC_SLSH,        RALT(KC_1),                  KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_TRNS,        LSFT(KC_1), LSFT(KC_RBRC),  LSFT(KC_7),     LSFT(KC_0),     LSFT(KC_6),                  KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_TRNS,        RALT(KC_4), KC_RBRC,        RALT(KC_LBRC),  RALT(KC_RBRC),  LSFT(KC_5), KC_NO,KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS,
                         SILENCE_DISCORD, MUTE_DISCORD, KC_CLEAR_FIELD, KC_BSPC,                    KC_SPC, KC_DEL, KC_TRNS, KC_TRNS
    ),
    [_SYMLAYERRIGHT] = LAYOUT(
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,                       KC_F6,          KC_F7,          KC_F8,          KC_F9,          KC_F10,         KC_PSCR,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,                       LSFT(KC_LBRC),  RALT(KC_QUOT),  RALT(KC_NUHS),  LSFT(KC_4),     RALT(KC_GRV),   KC_NO,
        KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,                     RALT(KC_3),     LSFT(KC_8),     LSFT(KC_9),     LSFT(KC_COMM),  LSFT(KC_2),     KC_NO,
        KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,KC_NO,        RALT(KC_2),     LSFT(KC_DOT),   KC_COMM,        KC_DOT,         KC_MINS,        KC_TRNS,
                        SILENCE_DISCORD, MUTE_DISCORD, KC_DEL, KC_BSPC,            KC_SPC, KC_DEL, KC_TRNS, KC_TRNS
    ),

    [_GAMING] = LAYOUT(
        TD(TD_ESC_GAMING_REVERT),   KC_1,   KC_2,   KC_3,   KC_4, KC_5,                     KC_6,   KC_7,   KC_8,    KC_9,   KC_0,      KC_MINS,
        KC_TAB,                     KC_Q,   KC_W,   KC_E,   KC_R, KC_T,                     KC_Y,   KC_U,   KC_I,    KC_O,   KC_P,      KC_RBRC,
        KC_LSFT,                    KC_A,   KC_S,   KC_D,   KC_F, KC_G,                     KC_H,   KC_J,   KC_K,    KC_L,   KC_SCLN,   KC_QUOT,
        KC_LCTL,                    KC_Z,   KC_X,   KC_C,   KC_V, KC_B, MS_BTN1, KC_MPLY,   KC_N,   KC_M,   KC_COMM, KC_DOT, KC_SLSH,   RIGHT_SHIFT,
                                        KC_LALT, KC_LGUI, KC_LALT, KC_SPC,           RIGHT_THUMB_SPACE, ENTER_MOD, KC_RGUI, KC_RALT
    ),
};


const uint16_t PROGMEM dual_thumb_layer_shift[] = {LEFT_THUMB_BACK, RIGHT_THUMB_SPACE, COMBO_END};

const uint16_t PROGMEM dual_shift_caps[] = {KC_LSFT, KC_RSFT, COMBO_END};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_QWERTY] = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },
    [_NAVLAYER] = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },
    [_SUPERLAYER] = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },
    [_CTRLLAYER] = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },
    [_SYMLAYERLEFT] = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU),  ENCODER_CCW_CW(RM_VALU, RM_VALD)  },
    [_SYMLAYERRIGHT] = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU),  ENCODER_CCW_CW(RM_VALU, RM_VALD)  },
    [_GAMING] = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },

};
#endif

 combo_t key_combos[] = {
   COMBO(dual_thumb_layer_shift, MO(_NAVLAYER)),
   COMBO(dual_shift_caps, KC_CAPS),
 };

 // Tap Dance definitions
 tap_dance_action_t tap_dance_actions[] = {
     [TD_ESC_GAMING] = ACTION_TAP_DANCE_LAYER_MOVE(KC_ESC, _GAMING),
     [TD_ESC_GAMING_REVERT] = ACTION_TAP_DANCE_LAYER_MOVE(KC_ESC, _QWERTY),
     [TD_C] = ACTION_TAP_DANCE_TAP_HOLD(KC_C, LCTL(KC_C)),
     [TD_T] = ACTION_TAP_DANCE_TAP_HOLD(KC_T, LCTL(KC_T)),
     [TD_R] = ACTION_TAP_DANCE_TAP_HOLD(KC_R, LCTL(KC_R)),
     [TD_N] = ACTION_TAP_DANCE_TAP_HOLD(KC_N, LCTL(KC_N)),
     [TD_Z] = ACTION_TAP_DANCE_TAP_HOLD(KC_Z, LCTL(KC_Z)),
     [TD_V] = ACTION_TAP_DANCE_TAP_HOLD(KC_V, LCTL(KC_V)),
     [TD_F] = ACTION_TAP_DANCE_TAP_HOLD(KC_F, LCTL(KC_F)),
     [TD_L] = ACTION_TAP_DANCE_TAP_HOLD(KC_L, LCTL(KC_L)),
 };

 bool should_process_keypress(void) { return true; }

bool is_broken_led(uint8_t led) {
    // Define keys with broken leds
    uint8_t dot = 19;

    if (led == dot) {
        return true;
    }

    return false;
}

bool is_numeric_row(uint8_t led) {
    if (led >= 6 && led < 12) {
        return true;
    }
    return false;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    // Set general color
    rgb_matrix_set_color_all(RGB_TEAL);

    if (get_highest_layer(layer_state) == _GAMING) {
        for (uint8_t i = 0; i < led_max; i++) {
            if (is_numeric_row(i)) {
                rgb_matrix_set_color(i, RGB_RED);
            }
        }
    }

    if (led_usb_state.caps_lock) {
        for (uint8_t i = 0; i < led_max; i++) {
            if (is_numeric_row(i)) {
                rgb_matrix_set_color(i, RGB_GREEN);
            }
        }
    }

    return false;
}

#ifdef OS_DETECTION_ENABLE
// On a USB bus reset / re-enumeration (e.g. a KVM switch), drop the accumulated
// setup-packet counters so the next host is detected from scratch. Without this,
// os_detection's counters are cumulative and never allow going back to Linux
// after a macOS session was seen.
void notify_usb_device_state_change_user(struct usb_device_state usb_device_state) {
    if (usb_device_state.configure_state == USB_DEVICE_STATE_INIT) {
        erase_wlength_data();
    }
}

// macOS uses Command (GUI) where PC layouts put Ctrl, so swap left Ctrl/GUI
// while a Mac is the detected host. Runtime-only: not written to EEPROM.
bool process_detected_host_os_user(os_variant_t detected_os) {
    keymap_config.swap_lctl_lgui = (detected_os == OS_MACOS);
    return true;
}
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Bigram handling
    if (!process_bigrams(keycode, record)) {
        return false;
    }

    // Custom Tap Dance handling
    if (!process_custom_tap_dance(keycode, record)) {
        return false;
    }

    switch (keycode) {
        case LT(0,KC_BSPC):
            if (!record->tap.count && record->event.pressed) {
                tap_code16(C(KC_BSPC));
                return false;
            }
            return true;
        case GRV_LIT:
            if (record->event.pressed) {
                SEND_STRING("[ "); // This would print the Grave accent in Spanish layout
            }
            return false; // Don’t let QMK process it further, this stops instead of processing the keycode
        /* KEYBOARD PET STATUS START */
        case KC_LCTL:
        case KC_RCTL:
            if (record->event.pressed) {
                isSneaking = true;
            } else {
                isSneaking = false;
            }
        #ifdef OCEAN_DREAM_ENABLE
            is_calm = (record->event.pressed) ? true : false;
        #endif
            break;
        case KC_SPC:
            if (record->event.pressed) {
                isJumping  = true;
                showedJump = false;
            } else {
                isJumping = false;
            }
            break;
        case KC_CLEAR_FIELD:
            if (record->event.pressed) {
                // Press and hold left Ctrl
                register_mods(MOD_BIT(KC_LSFT));
                // Tap End
                tap_code16(KC_END);
                // Release left Ctrl
                unregister_mods(MOD_BIT(KC_LSFT));
                // Tap Backspace
                tap_code16(KC_BSPC);
                return false;
            }
            return true;

            /* KEYBOARD PET STATUS END */
        }

        return true;
    }
