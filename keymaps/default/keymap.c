// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include <avr/io.h>

static bool is_muted = false;
static uint8_t pwm_counter = 0;
#define PWM_MAX 20
#define POWER_LED_DUTY 1
#define MUTE_LED_DUTY 5

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        LGUI(KC_V),           LGUI(KC_C),           LGUI(KC_Z),
        LGUI(KC_F),           LGUI(KC_S),           LGUI(KC_X),
        LGUI(KC_TAB),         LCTL(LGUI(KC_Q)),     LGUI(LSFT(KC_4))
    )
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) }
};
#endif

void keyboard_post_init_user(void) {
    DDRB |= (1 << 2);
    DDRB |= (1 << 3);
    PORTB &= ~(1 << 3);
    DDRB &= ~(1 << 6);
    PORTB |= (1 << 6);
}

void matrix_scan_user(void) {
    pwm_counter++;
    if (pwm_counter >= PWM_MAX) {
        pwm_counter = 0;
    }

    if (pwm_counter < POWER_LED_DUTY) {
        PORTB |= (1 << 2);
    } else {
        PORTB &= ~(1 << 2);
    }

    if (is_muted && pwm_counter < MUTE_LED_DUTY) {
        PORTB |= (1 << 3);
    } else {
        PORTB &= ~(1 << 3);
    }

    static bool last_sw_state = true;
    bool current_sw_state = (PINB & (1 << 6)) != 0;

    if (last_sw_state && !current_sw_state) {
        is_muted = !is_muted;
        tap_code(KC_MUTE);
    }
    last_sw_state = current_sw_state;
}
