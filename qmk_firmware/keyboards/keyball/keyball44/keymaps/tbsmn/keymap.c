/*
Copyright 2022 @Yowkees
Copyright 2022 MURAOKA Taro (aka KoRoN, @kaoriya)

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

#include "quantum.h"
#include "dynamic_keymap.h"
#include "features/achordion.h"
// #include "features/tap_flow.h"
#ifdef OS_DETECTION_ENABLE
#    include "os_detection.h"
#endif

// Custom keycodes: reload the dynamic keymap from flash, and cycle the OS base.
enum { KBRESET = QK_USER_0, OSCYCLE = QK_USER_1 };

// ── OS Logos ──────────────────────────────────────────────────────────────────
#ifdef OLED_ENABLE
static const char PROGMEM arch_logo[] = {
// 'image_processing20210620-25158-1ylk62z', 128x32px
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x80, 0x80, 0xc0, 0xc0, 0xe0, 0x60, 0xd0, 0xe0, 0xf8, 0xfc, 0x7c, 0x1e, 0x06, 0x01, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x80, 0x80, 0x80, 0xc0, 0xc0, 0xe0, 0xe0, 0xf0, 0xf0, 0xf8, 0xf8, 0xfc, 0xfc, 0xfe, 0xfe, 
0xff, 0xff, 0xff, 0x3f, 0x1f, 0x1f, 0x1f, 0x0f, 0x0f, 0x0f, 0x0f, 0x01, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x01, 0x01, 0x01, 0x03, 0x03, 0x07, 0x07, 0x0f, 0x0f, 0x17, 0x1d, 0x3f, 0x3f, 0x7f, 0x7f, 
0xff, 0xff, 0xff, 0xfc, 0xf8, 0xf8, 0xf8, 0xf0, 0xf0, 0xf0, 0xf8, 0x80, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x01, 0x01, 0x03, 0x03, 0x07, 0x07, 0x0f, 0x0f, 0x1f, 0x3f, 0x3e, 0x78, 0x60, 0x80, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

static const char PROGMEM macos_logo[] = {
// 'logo-apple-2048-3521261872', 128x32px
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xc0, 0xc0, 0x80, 0x80, 0x00, 0x00, 
0x00, 0x00, 0x80, 0x80, 0xc0, 0xe0, 0xf0, 0xf0, 0xe0, 0xe0, 0xc0, 0x80, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x0c, 0x1c, 0x3c, 0x78, 0x78, 0x70, 0x4f, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x1e, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3c, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x7f, 0x3c, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x07, 0x07, 0x07, 0x0f, 
0x0f, 0x0f, 0x0f, 0x07, 0x07, 0x07, 0x07, 0x03, 0x03, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
#endif

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  // Layer 0 = macOS base, 1 = thin Linux overlay, 2 = nav, 3 = macOS symbols,
  // 4 = QWERTY/mouse, 5 = Linux symbols, 6 = Fn.
  [0] = LAYOUT_right_ball(
    TO(0)          , KC_Y           , KC_Z           , KC_U           , KC_A           , KC_Q           , KC_P           , KC_B           , KC_M           , KC_L           , KC_F           , KC_J           ,
    KC_ESC         , LCTL_T(KC_C)   , LALT_T(KC_S)   , LT(3, KC_I)    , LGUI_T(KC_E)   , KC_O           , KC_D           , RGUI_T(KC_T)   , LT(3, KC_N)    , RALT_T(KC_R)   , RCTL_T(KC_H)   , KC_MINS        ,
    LSFT(LGUI(KC_4)), KC_V           , KC_X           , KC_LBRC        , KC_QUOT        , KC_SCLN        , KC_W           , KC_G           , KC_COMM        , KC_DOT         , KC_K           , C(KC_TAB)      ,
              MO(6)          , KC_SPC         , LT(2, KC_TAB)  , LSFT_T(KC_SPC) , KC_ESC         ,   KC_ENT         , RSFT_T(KC_BSPC), A(KC_F16)      
  ),

  [1] = LAYOUT_right_ball(
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        ,
    _______        , _______        , _______        , LT(5, KC_I)    , _______        , _______        , _______        , _______        , LT(5, KC_N)    , _______        , _______        , _______        ,
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        ,
              _______        , _______        , _______        , _______        , _______        ,   _______        , _______        , _______        
  ),

  [2] = LAYOUT_right_ball(
    DT_PRNT        , _______        , _______        , KC_UP          , KC_F3          , KC_PGUP        , S(KC_RBRC)     , KC_7           , KC_8           , KC_9           , KC_RBRC        , KC_SLSH        ,
    DT_UP          , KC_LCTL        , KC_LEFT        , KC_DOWN        , KC_RGHT        , KC_PGDN        , S(KC_7)        , RGUI_T(KC_4)   , KC_5           , RALT_T(KC_6)   , RCTL_T(KC_DOT) , S(KC_RBRC)     ,
    DT_DOWN        , _______        , _______        , _______        , KC_F1          , _______        , S(KC_0)        , KC_1           , KC_2           , KC_3           , KC_COMM        , S(KC_7)        ,
              _______        , _______        , _______        , _______        , _______        ,   KC_DEL         , LSFT_T(KC_0)   , _______        
  ),

  [3] = LAYOUT_right_ball(
    _______        , _______        , S(KC_SLSH)     , A(KC_5)        , A(KC_6)        , KC_GRV         , S(KC_1)        , KC_NUBS        , S(KC_NUBS)     , S(KC_0)        , S(KC_6)        , A(KC_L)        ,
    _______        , KC_BSLS        , S(KC_7)        , A(KC_8)        , A(KC_9)        , S(KC_RBRC)     , S(KC_MINS)     , S(KC_8)        , S(KC_9)        , KC_SLSH        , A(KC_SLSH)     , KC_EQL         ,
    _______        , S(KC_EQL)      , S(KC_4)        , A(KC_7)        , A(KC_N)        , KC_NUHS        , KC_RBRC        , S(KC_5)        , S(KC_2)        , S(KC_NUHS)     , S(KC_GRV)      , _______        ,
              _______        , _______        , _______        , _______        , _______        ,   _______        , _______        , _______        
  ),

  [4] = LAYOUT_right_ball(
    KC_TAB         , KC_T           , KC_Q           , KC_W           , KC_E           , KC_R           , KC_MS_WH_UP    , KC_MS_BTN3     , KC_LSFT        , KC_MS_BTN6     , KC_F2          , G(KC_F)        ,
    KC_ESC         , KC_LSFT        , KC_A           , KC_S           , KC_D           , KC_F           , KC_MS_WH_DOWN  , KC_MS_BTN1     , KC_MS_BTN2     , KC_LCTL        , KC_F3          , G(KC_1)        ,
    KC_ENT         , KC_C           , KC_1           , KC_X           , KC_C           , KC_V           , KC_H           , KC_1           , KC_2           , KC_3           , KC_N           , A(KC_F4)       ,
              KC_I           , KC_LALT        , KC_LCTL        , KC_SPC         , KC_G           ,   KC_V           , KC_M           , TO(0)          
  ),

  [5] = LAYOUT_right_ball(
    _______        , _______        , S(KC_SLSH)     , RALT(KC_8)     , RALT(KC_9)     , KC_GRV         , S(KC_1)        , KC_NUBS        , S(KC_NUBS)     , S(KC_0)        , S(KC_6)        , RALT(KC_Q)     ,
    _______        , RALT(KC_MINS)  , S(KC_7)        , RALT(KC_7)     , RALT(KC_0)     , S(KC_RBRC)     , S(KC_MINS)     , S(KC_8)        , S(KC_9)        , KC_SLSH        , RSFT(KC_SLSH)  , KC_EQL         ,
    _______        , S(KC_EQL)      , S(KC_4)        , RALT(KC_NUBS)  , RALT(KC_RBRC)  , KC_NUHS        , KC_RBRC        , S(KC_5)        , S(KC_2)        , S(KC_NUHS)     , S(KC_GRV)      , _______        ,
              _______        , _______        , _______        , _______        , _______        ,   _______        , _______        , _______        
  ),

  [6] = LAYOUT_right_ball(
    SSNP_FRE       , SSNP_VRT       , SSNP_HOR       , _______        , AML_TO         , RGB_TOG        , KC_PGUP        , KC_F7          , KC_F8          , KC_F9          , _______        , KC_KB_VOLUME_UP,
    QK_BOOT        , SCRL_DVD       , CPI_I100       , CPI_I1K        , AML_I50        , RGB_HUI        , KC_PGDN        , KC_MS_BTN1     , SCRL_MO        , KC_MS_BTN2     , KC_MS_BTN3     , KC_KB_VOLUME_DOWN,
    KBRESET        , SCRL_DVI       , CPI_D100       , CPI_D1K        , AML_D50        , OSCYCLE        , _______        , SCRL_MO        , _______        , _______        , _______        , KC_KB_MUTE     ,
              _______        , KBC_SAVE       , _______        , _______        , _______        ,   _______        , _______        , TO(4)          
  ),
};

const uint16_t PROGMEM mouse_combo1[] = {RGUI_T(KC_T), LT(3, KC_N), COMBO_END};
const uint16_t PROGMEM mouse_combo2[] = {LT(3, KC_N), RALT_T(KC_R), COMBO_END};
const uint16_t PROGMEM mouse_combo3[] = {RGUI_T(KC_T), LT(3, KC_N), RALT_T(KC_R), COMBO_END};
const uint16_t PROGMEM plus_combo[] = {RGUI_T(KC_4), KC_5, COMBO_END};
const uint16_t PROGMEM minus_combo[] = {KC_5, RALT_T(KC_6), COMBO_END};
const uint16_t PROGMEM asterisk_combo[] = {KC_1, KC_2, COMBO_END};
const uint16_t PROGMEM slash_combo[] = {KC_2, KC_3, COMBO_END};
const uint16_t PROGMEM qutebrowser_back[] = {KC_B, KC_M, COMBO_END};
const uint16_t PROGMEM qutebrowser_forward[] = {KC_M, KC_L, COMBO_END};
const uint16_t PROGMEM qutebrowser_history_back[] = {KC_G, KC_COMM, COMBO_END};
const uint16_t PROGMEM qutebrowser_history_forward[] = {KC_COMM, KC_DOT, COMBO_END};
const uint16_t PROGMEM pageup_combo[] = {KC_P, KC_B, COMBO_END};
const uint16_t PROGMEM pagedown_combo[] = {KC_W, KC_G, COMBO_END};
const uint16_t PROGMEM move_left_combo[] = {LALT_T(KC_S), LT(3, KC_I), COMBO_END};
const uint16_t PROGMEM move_right_combo[] = {LT(3, KC_I), LGUI_T(KC_E), COMBO_END};
const uint16_t PROGMEM move_up_combo[] = {(KC_U), (KC_A), COMBO_END};
const uint16_t PROGMEM move_down_combo[] = {(KC_LBRC), (KC_QUOT), COMBO_END};
const uint16_t PROGMEM ralt_rgui_combo[] = {RGUI_T(KC_T), RALT_T(KC_R), COMBO_END};
const uint16_t PROGMEM ralt_rctl_combo[] = {RCTL_T(KC_H), RALT_T(KC_R), COMBO_END};
const uint16_t PROGMEM lalt_lgui_combo[] = {LGUI_T(KC_E), LALT_T(KC_S), COMBO_END};
const uint16_t PROGMEM lalt_lctl_combo[] = {LCTL_T(KC_C), LALT_T(KC_S), COMBO_END};
combo_t key_combos[] = {
    COMBO(mouse_combo1, KC_MS_BTN1),
    COMBO(mouse_combo2, KC_MS_BTN2),
    COMBO(mouse_combo3, KC_MS_BTN3),
    COMBO(plus_combo, KC_RBRC),
    COMBO(minus_combo, KC_SLSH),
    COMBO(asterisk_combo, LSFT(KC_RBRC)),
    COMBO(slash_combo, LSFT(KC_7)),
    COMBO(qutebrowser_back, LSFT(KC_H)),
    COMBO(qutebrowser_forward, LSFT(KC_L)),
    COMBO(qutebrowser_history_back, LSFT(KC_J)),
    COMBO(qutebrowser_history_forward, LSFT(KC_K)),
    COMBO(pageup_combo, KC_PAGE_UP),
    COMBO(pagedown_combo, KC_PAGE_DOWN),
    COMBO(move_right_combo, LALT(KC_E)),
    COMBO(move_left_combo, LALT(KC_S)),
    COMBO(move_up_combo, LALT(KC_U)),
    COMBO(move_down_combo, LALT(KC_I)),
    COMBO(ralt_rgui_combo, RALT(KC_RGUI)),
    COMBO(ralt_rctl_combo, RALT(KC_RCTL)),
    COMBO(lalt_lgui_combo, LALT(KC_LGUI)),
    COMBO(lalt_lctl_combo, LALT(KC_LCTL)),
};
// clang-format on

// The Linux base is a thin layer 1 overlay. Match combos against layer 0 so the
// existing LT(3,KC_I/N) combo definitions work unchanged and transparent keys
// resolve through the macOS base.
uint8_t combo_ref_from_layer(uint8_t layer) {
    return (layer == 1) ? 0 : layer;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    uint8_t base = get_highest_layer(default_layer_state);
    uint8_t top  = get_highest_layer(state);
    // Scroll mode on the OS-specific symbol layer only.
    keyball_set_scroll_mode(base == 1 ? (top == 5) : (top == 3));
    return state;
}
 
//------- OS base selection
static uint8_t os_override = 0;  // 0 = auto, 1 = macOS, 2 = Linux
static os_variant_t last_os = OS_UNSURE;

static os_variant_t effective_os(void) {
    if (os_override == 1) { return OS_MACOS; }
    if (os_override == 2) { return OS_LINUX; }
    return detected_host_os();
}

static void apply_base_layer(void) {
    os_variant_t os = effective_os();
    uint8_t base = (os == OS_LINUX || os == OS_WINDOWS) ? 1 : 0;
    default_layer_set((layer_state_t)1 << base);
}

//-------  achordion
bool process_record_user(uint16_t keycode, keyrecord_t* record) {
  if (!process_achordion(keycode, record)) { return false; }

  if (keycode == KBRESET) {
    if (record->event.pressed) {
      dynamic_keymap_reset();
    }
    return false;
  }

  if (keycode == OSCYCLE) {
    if (record->event.pressed) {
      os_override = (os_override + 1) % 3;  // auto -> macOS -> Linux -> auto
      apply_base_layer();
    }
    return false;
  }

  // Your macros ...

  return true;
}

void housekeeping_task_user(void) {
  achordion_task();

  if (os_override == 0) {
    os_variant_t os = detected_host_os();
    if (os != OS_UNSURE && os != last_os) {
      last_os = os;
      apply_base_layer();
    }
  }
}

bool achordion_chord(uint16_t tap_hold_keycode,
                     keyrecord_t* tap_hold_record,
                     uint16_t other_keycode,
                     keyrecord_t* other_record) {
  // // Exceptionally consider the following chords as holds, even though they
  // // are on the same hand in Dvorak.
    switch (tap_hold_keycode) {
      case LT(2, KC_TAB):
        return true;
      // case RSFT_T(KC_BSPC):
      //   return true;
      // case LSFT_T(KC_SPC):
      //   return true;

  //   case HOME_A:  // A + U.
  //     if (other_keycode == HOME_U) { return true; }
  //     break;
  //
  // case HOME_S:  // S + H and S + G.
  // if (other_keycode == HOME_H || other_keycode == KC_G) { return true; }
  // break;
  }
  //
  // // Also allow same-hand holds when the other key is in the rows below the
  // // alphas. I need the `% (MATRIX_ROWS / 2)` because my keyboard is split.
  // if (other_record->event.key.row % (MATRIX_ROWS / 2) >= 4) { return true; }
  
    //Fix for combos
    if (!IS_KEYEVENT(other_record->event)) {
        return true;
    }

switch (other_keycode) {
  case QK_MOD_TAP ... QK_MOD_TAP_MAX:
  case QK_LAYER_TAP ... QK_LAYER_TAP_MAX:
    other_keycode &= 0xff;  // Get base keycode.
}
// Allow same-hand holds with non-alpha keys.
if (other_keycode > KC_Z) { return true; }

  // Otherwise, follow the opposite hands rule.
  return achordion_opposite_hands(tap_hold_record, other_record);
}

uint16_t achordion_timeout(uint16_t tap_hold_key) {
  if (tap_hold_key == LT(3, KC_N) || tap_hold_key == LT(5, KC_N)) {
    return 0;  // Bypass Achordion for the scroll-layer keys
  }
  return 800;  // Normal timeout for other keys
}

// bool achordion_eager_mod(uint8_t mod) {
//   switch (mod) {
//     case LT(3, KC_N):
//       return true;
//
//     default:
//       return false;
//   }
// }

//-------

// uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
//     switch (keycode) {
//         case RSFT_T(KC_BSPC):
//             return TAPPING_TERM - 25;
//         case LSFT_T(KC_SPC):
//             return TAPPING_TERM - 25;
//         default:
//             return TAPPING_TERM;
//     }
// }

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case RSFT_T(KC_BSPC):
            // Immediately select the hold action when another key is pressed.
            return true;
        case LSFT_T(KC_SPC):
            // Immediately select the hold action when another key is pressed.
            return true;
        default:
            // Do not select the hold action when another key is pressed.
            return false;
    }
}

// bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
//     switch (keycode) {
//         case LSFT_T(KC_SPC):
//             return true;
//         default:
//             return IS_QK_MOD_TAP(keycode);
//     }
// }
    //



//---------------TAP-FLOW
// bool is_tap_flow_key(uint16_t keycode) {
//     switch (keycode) {
//         // Extract the tap keycode from mod-tap/layer-tap keys
//         case QK_MOD_TAP ... QK_MOD_TAP_MAX:
//             keycode = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
//             break;
//         case QK_LAYER_TAP ... QK_LAYER_TAP_MAX:
//             keycode = QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
//             break;
//     }
//     switch (keycode) {
//         case KC_A ... KC_Z:
//         case KC_COMM:
//         case KC_DOT:
//         case KC_SCLN:
//         case KC_SLSH:
//             return true;
//         case KC_SPC:  // ← removed: Space/Shift key bypasses Tap Flow entirely
//             return false;
//     }
//     return false;
// }
//
// bool process_record_user(uint16_t keycode, keyrecord_t* record) {
//     if (!process_tap_flow(keycode, record)) { return false; }
//     // your other code...
//     return true;
// }

// ----------------Original OLED CONFIG
// #ifdef OLED_ENABLE
//
// #    include "lib/oledkit/oledkit.h"
//
// void oledkit_render_info_user(void) {
//     keyball_oled_render_keyinfo();
//     keyball_oled_render_ballinfo();
//     keyball_oled_render_layerinfo();
// }
// #endif

#ifdef OLED_ENABLE

#    include "lib/oledkit/oledkit.h"

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}

void oledkit_render_logo_user(void) {
    switch (effective_os()) {
        case OS_MACOS:
        case OS_IOS:
            oled_write_raw_P(macos_logo, sizeof(macos_logo));
            break;
        case OS_LINUX:
            oled_write_raw_P(arch_logo, sizeof(arch_logo));
            break;
        case OS_WINDOWS:
            oled_write_P(PSTR("  Windows\n  symbols"), false);
            break;
        default:
            oled_write_P(PSTR("  Detecting\n    OS..."), false);
            break;
    }
}

#endif
