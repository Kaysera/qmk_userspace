#pragma once
#include "quantum.h"
#include "keycode_aliases.h"

enum layer_number {
  _QWERTY = 0,
  _NAVLAYER,
  _SYMLAYERLEFT,
  _SYMLAYERRIGHT,
  _FUNLAYER,
  _SUPERLAYER,
  _CTRLLAYER,
  _GAMING,
};

// Tap Dance enum
enum {
    TD_ESC_GAMING,
    TD_ESC_GAMING_REVERT,
    TD_LGUI_MUTE,
    TD_LALT_DOUBLE_MUTE,
    TD_C,
    TD_T,
    TD_R,
    TD_N,
    TD_Z,
    TD_V,
    TD_F,
    TD_L,
};

// Custom Keycodes
enum custom_keycodes {
    KC_QWERTY = SAFE_RANGE,
    KC_GAMING,
    KC_NAVLAYER,
    KC_SYMLAYER,
    KC_MODLAYER,
    KC_PRVWD,
    KC_NXTWD,
    KC_LSTRT,
    KC_LEND,
    KC_DLINE,
    KC_BSPC_DEL,
    KC_LAYER,
    GRV_LIT,
    KC_CLEAR_FIELD
};

#ifdef OLED_ENABLE
#    include "oled_setup.h"
#endif
