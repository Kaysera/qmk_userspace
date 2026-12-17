#include "bigrams.h"
#include "kaysera.h"

bigram_t bigrams[] = {
    {LSFT(KC_8), KC_K, LSFT(KC_9)},  // ( + k → )
    {LSFT(KC_2), KC_SCLN, LSFT(KC_2)},  // " + ñ → "
    {LSFT(KC_0), KC_SCLN, LSFT(KC_2)},  // = + ñ → "
    {LSFT(KC_0), KC_F, LSFT(KC_0)},  // = + f → =
    {LSFT(KC_RBRC), KC_S, LSFT(KC_RBRC)},  // * + s → *
    {LSFT(KC_9), KC_M, LSFT(KC_DOT)},  // ) + m → :
    {LSFT(KC_2), KC_K, LSFT(KC_9)},  // " + k → )
    {LSFT(KC_2), KC_M, LSFT(KC_DOT)},  // " + m → :
    {LSFT(KC_8), KC_SCLN, LSFT(KC_2)},  // ( + ñ → "
    {KC_SLSH, KC_E, LSFT(KC_NUBS)},  // - + e → >
    {RALT(KC_LBRC), KC_SCLN, LSFT(KC_2)},  // [ + ñ → "
    {RALT(KC_RBRC), KC_M, LSFT(KC_DOT)},  // ] + m → :
    {RALT(KC_LBRC), KC_M, LSFT(KC_DOT)},  // [ + m → :
    {RALT(KC_QUOT), KC_SCLN, LSFT(KC_2)},  // { + ñ → "
    {KC_NUBS, KC_F, LSFT(KC_0)},  // < + f → =
    {LSFT(KC_NUBS), KC_F, LSFT(KC_0)},  // > + f → =
    {LSFT(KC_1), KC_F, LSFT(KC_0)},  // ! + f → =
    {RALT(KC_4), KC_D, LSFT(KC_7)},  // ~ + d → /
};

/*
()
""
="
==
**
):
")
":
("
->
["
]:
[:
{"
<=
>=
!=
~/
 */

#define BIGRAM_TIMEOUT 350  // milliseconds

static uint16_t last_bigram_opener = KC_NO;
static uint16_t bigram_timer = 0;
static bool bigram_from_oneshot = false;

bool process_bigrams(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        // Check if this key triggers a bigram (was preceded by opener)
        for (size_t i = 0; i < sizeof(bigrams) / sizeof(bigrams[0]); i++) {
            if (keycode == bigrams[i].trigger && last_bigram_opener == bigrams[i].opener) {
                // Only process bigram if it was initiated from oneshot layer
                if (!bigram_from_oneshot) {
                    last_bigram_opener = KC_NO;
                    return true;
                }

                // Check if within timeout window
                if (timer_elapsed(bigram_timer) < BIGRAM_TIMEOUT) {
                    tap_code16(bigrams[i].closer);

                    // Check if the closer is an opener for another bigram (chaining)
                    bool chained = false;
                    for (size_t j = 0; j < sizeof(bigrams) / sizeof(bigrams[0]); j++) {
                        if (bigrams[i].closer == bigrams[j].opener) {
                            last_bigram_opener = bigrams[i].closer;
                            bigram_timer = timer_read();
                            chained = true;
                            break;
                        }
                    }
                    if (!chained) {
                        last_bigram_opener = KC_NO;
                        bigram_from_oneshot = false;
                    }
                    return false;
                } else {
                    // Timeout - reset state and let key pass through normally
                    last_bigram_opener = KC_NO;
                    bigram_from_oneshot = false;
                }
            }
        }

        // Check if this key is an opener (starts a bigram)
        bool is_opener = false;
        for (size_t i = 0; i < sizeof(bigrams) / sizeof(bigrams[0]); i++) {
            if (keycode == bigrams[i].opener) {
                // Check if oneshot layer is currently active
                uint8_t oneshot_layer = get_oneshot_layer();
                bigram_from_oneshot = (oneshot_layer == _SYMLAYERLEFT || oneshot_layer == _SYMLAYERRIGHT);

                last_bigram_opener = bigrams[i].opener;
                bigram_timer = timer_read();
                is_opener = true;
                break;
            }
        }

        // Only reset bigram state if key is not an opener
        if (!is_opener) {
            last_bigram_opener = KC_NO;
            bigram_from_oneshot = false;
        }
    }
    return true;
}
