// Copyright 2024 sdk66 (@sdk66)
// Copyright 2026 R65 tri-mode port
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "rgb_record/rgb_record.h"

enum layers {
    _BL = 0,
    _FL,
    _MBL,
    _MFL,
    _DEFA,
};

// Layers 0-3 recovered from the stock firmware (rk839uk_3m_via_v14), ISO layout.
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BL] = LAYOUT( /* win base */
        KC_ESC,    KC_1,      KC_2,      KC_3,      KC_4,      KC_5,      KC_6,      KC_7,      KC_8,      KC_9,      KC_0,      KC_MINS,   KC_EQL,    KC_BSPC,   KC_MUTE,   
        KC_TAB,    KC_Q,      KC_W,      KC_E,      KC_R,      KC_T,      KC_Y,      KC_U,      KC_I,      KC_O,      KC_P,      KC_LBRC,   KC_RBRC,   KC_ENT,    KC_DEL,    
        KC_CAPS,   KC_A,      KC_S,      KC_D,      KC_F,      KC_G,      KC_H,      KC_J,      KC_K,      KC_L,      KC_SCLN,   KC_QUOT,   KC_BSLS,   KC_PGUP,   
        KC_LSFT,   KC_NUBS,   KC_Z,      KC_X,      KC_C,      KC_V,      KC_B,      KC_N,      KC_M,      KC_COMM,   KC_DOT,    KC_SLSH,   KC_RSFT,   KC_UP,     KC_PGDN,   
        KC_LCTL,   KC_LGUI,   KC_LALT,   KC_SPC,    KC_RALT,   MO(_FL),   KC_LEFT,   KC_DOWN,   KC_RGHT
    ),
    [_FL] = LAYOUT( /* win fn */
        KC_GRV,    KC_F1,     KC_F2,     KC_F3,     KC_F4,     KC_F5,     KC_F6,     KC_F7,     KC_F8,     KC_F9,     KC_F10,    KC_F11,    KC_F12,    _______,   _______,   
        _______,   KC_BT1,    KC_BT2,    KC_BT3,    _______,   _______,   _______,   _______,   _______,   MO(_DEFA), KC_2G4,    KC_HOME,   KC_SCRL,   HS_BATQ,   KC_INS,    
        _______,   XXXXXXX,   TO(_MBL),  _______,   _______,   _______,   _______,   _______,   _______,   MO(_DEFA), _______,   KC_PSCR,   RM_NEXT,   KC_PAUS,   
        _______,   _______,   _______,   _______,   _______,   _______,   NK_TOGG,   _______,   _______,   RM_HUEU,   _______,   _______,   MO(_DEFA), RM_VALU,   KC_END,    
        _______,   GU_TOGG,   _______,   EE_CLR,    _______,   _______,   RM_SPDD,   RM_VALD,   RM_SPDU
    ),
    [_MBL] = LAYOUT( /* mac base */
        KC_ESC,    KC_1,      KC_2,      KC_3,      KC_4,      KC_5,      KC_6,      KC_7,      KC_8,      KC_9,      KC_0,      KC_MINS,   KC_EQL,    KC_BSPC,   KC_MUTE,   
        KC_TAB,    KC_Q,      KC_W,      KC_E,      KC_R,      KC_T,      KC_Y,      KC_U,      KC_I,      KC_O,      KC_P,      KC_LBRC,   KC_RBRC,   KC_ENT,    KC_DEL,    
        KC_CAPS,   KC_A,      KC_S,      KC_D,      KC_F,      KC_G,      KC_H,      KC_J,      KC_K,      KC_L,      KC_SCLN,   KC_QUOT,   KC_BSLS,   KC_PGUP,   
        KC_LSFT,   KC_NUBS,   KC_Z,      KC_X,      KC_C,      KC_V,      KC_B,      KC_N,      KC_M,      KC_COMM,   KC_DOT,    KC_SLSH,   KC_RSFT,   KC_UP,     KC_PGDN,   
        KC_LCTL,   KC_LALT,   KC_LGUI,   KC_SPC,    KC_RGUI,   MO(_MFL),  KC_LEFT,   KC_DOWN,   KC_RGHT
    ),
    [_MFL] = LAYOUT( /* mac fn */
        KC_GRV,    KC_F1,     KC_F2,     KC_F3,     KC_F4,     KC_F5,     KC_F6,     KC_F7,     KC_F8,     KC_F9,     KC_F10,    KC_F11,    KC_F12,    _______,   _______,   
        _______,   KC_BT1,    KC_BT2,    KC_BT3,    _______,   _______,   _______,   _______,   _______,   MO(_DEFA), KC_2G4,    KC_HOME,   KC_SCRL,   HS_BATQ,   KC_INS,    
        _______,   TO(_BL),   XXXXXXX,   _______,   _______,   _______,   _______,   _______,   _______,   MO(_DEFA), _______,   KC_PSCR,   RM_NEXT,   KC_PAUS,   
        _______,   _______,   _______,   _______,   _______,   _______,   NK_TOGG,   _______,   _______,   RM_HUEU,   _______,   _______,   MO(_DEFA), RM_VALU,   KC_END,    
        _______,   _______,   _______,   EE_CLR,    _______,   _______,   RM_SPDD,   RM_VALD,   RM_SPDU
    ),
    [_DEFA] = LAYOUT( /* Fn + O/L/RShift: bootloader & factory tests */
        QK_BOOT,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   
        _______,   _______,   BT_TEST,   _______,   _______,   _______,   _______,   _______,   _______,   KC_TEST,   _______,   _______,   _______,   _______,   _______,   
        _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   KC_TEST,   _______,   _______,   _______,   _______,   
        _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   
        _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______
    ),
};

const uint16_t PROGMEM rgbrec_default_effects[RGBREC_CHANNEL_NUM][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   
        ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   
        ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   
        ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   
        ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________,   ________
    ),
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BL]   = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [_FL]   = {ENCODER_CCW_CW(_______, _______)},
    [_MBL]  = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [_MFL]  = {ENCODER_CCW_CW(_______, _______)},
    [_DEFA] = {ENCODER_CCW_CW(_______, _______)},
};
#endif
// clang-format on
