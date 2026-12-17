BOOTMAGIC_ENABLE = no       # Enable Bootmagic Lite
EXTRAKEY_ENABLE = yes       # Audio control and System control
CONSOLE_ENABLE = no         # Console for debug
COMMAND_ENABLE = no         # Commands for debug and configuration
NKRO_ENABLE = yes
BACKLIGHT_ENABLE = no       # Enable keyboard backlight functionality (no pin defined on this board)
AUDIO_ENABLE = no           # Audio output
RGBLIGHT_ENABLE = no        # Enable WS2812 RGB underlight.
SWAP_HANDS_ENABLE = no      # Enable one-hand typing

OLED_ENABLE = yes           # OLED display
COMBO_ENABLE = yes
WPM_ENABLE = yes
SPLIT_KEYBOARD = yes
OS_DETECTION_ENABLE = yes   # Detect host OS (macOS/Windows/Linux) over USB
OPT_DEFS += -DSPLIT_DETECTED_OS_ENABLE  # Share the detected OS with the slave side, which renders the OLED logo
ENCODER_MAP_ENABLE = yes
MOUSEKEY_ENABLE = yes       # Mouse keys
TAP_DANCE_ENABLE = yes

SRC += features/bigrams.c
SRC += features/custom_tap_dance.c

ifeq ($(strip $(OLED_ENABLE)), yes)
    SRC += oled_setup.c

    OCEAN_DREAM_ENABLE ?= yes
    ifeq ($(strip $(OCEAN_DREAM_ENABLE)), yes)
        SRC += ocean_dream.c
        OPT_DEFS += -DOCEAN_DREAM_ENABLE
    endif

    LUNA_ENABLE ?= yes
    ifeq ($(strip $(LUNA_ENABLE)), yes)
        SRC += luna.c
        OPT_DEFS += -DLUNA_ENABLE
    endif
endif
