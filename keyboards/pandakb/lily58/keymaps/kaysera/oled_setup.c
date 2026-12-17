/*
 * Copyright QMK Community
 * Copyright 2021 Tyler Thrailkill (@snowe/@snowe2010) <tyler.b.thrailkill@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifdef OLED_ENABLE

#    include QMK_KEYBOARD_H
#    include "quantum.h"
#    include "kaysera.h"

#    include <stdio.h>

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270;
}

void oled_render_layer_state(void) {
    oled_write_P(PSTR("Layer"), false);
    switch (get_highest_layer(layer_state)) {

        case _QWERTY:
            oled_write("Base ", false);
            break;
        case _NAVLAYER:
            oled_write("Nav  ", false);
            break;
        case _SYMLAYERRIGHT:
            oled_write("Syms ", false);
            break;
        case _SYMLAYERLEFT:
            oled_write("Syms ", false);
            break;
        case _SUPERLAYER:
            oled_write("Super", false);
            break;
        case _GAMING:
            oled_write("Games", false);
            break;
        default:
            oled_write("Undef", false);
    }
}

void render_bootmagic_status(void) {
    oled_set_cursor(2, 3);

    /* Logo reflects the host OS reported by os_detection */
    static const char PROGMEM logo[][2][3] = {
        {{0x97, 0x98, 0}, {0xb7, 0xb8, 0}},  // Windows
        {{0x95, 0x96, 0}, {0xb5, 0xb6, 0}},  // Apple
        {{0x99, 0x9a, 0}, {0xb9, 0xba, 0}},  // Linux
    };

    uint8_t logo_index = 0;
#ifdef OS_DETECTION_ENABLE
    switch (detected_host_os()) {
        case OS_LINUX:
            logo_index = 2;
            break;
        case OS_MACOS:
            logo_index = 1;
            break;
        default:
            break;
    }
#endif

    oled_write_P(logo[logo_index][0], false);
    oled_write_P(PSTR("   "), false);
    oled_write_P(logo[logo_index][1], false);
    oled_set_cursor(0, 6);

    oled_write_P(PSTR("WPM: "), false);


    char wpm[6];
    itoa(get_current_wpm(), wpm, 10);
    oled_write_ln(wpm, false);

    oled_set_cursor(0, 11);
    oled_write("CPSLK", led_usb_state.caps_lock);
}

bool oled_task_user(void) {
    if (!is_oled_on()) {
        return false; // Prevent both master and slave from updating when off
    }

    if (!is_keyboard_master()) {
        oled_render_layer_state();
        render_bootmagic_status();

#    ifdef LUNA_ENABLE
        led_usb_state = host_keyboard_led_state();
        render_luna(0, 13);
#    endif
    } else {
        led_usb_state = host_keyboard_led_state();
#    ifdef OCEAN_DREAM_ENABLE
        render_stars();
#    endif
    }
    return false;
}

#endif  // OLED_DRIVER_ENABLE
