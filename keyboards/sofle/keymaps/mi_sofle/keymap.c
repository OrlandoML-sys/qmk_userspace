// Copyright 2026 Orlando Madrigal
// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

enum custom_layers { 
	_BASE = 0, 
	_LoL, 
	_NUMPAD, 
	_FUNC, 
	_CAPAS,
	_FIGHTERS,
	_SHOOTERS,
	_LITE, 
	_ARPG,  
	_METROIDVANIAS, 
	_ROGUELIKES,
	_MENU
};

enum custom_keycodes{ 
	MACRO_R = SAFE_RANGE, 
	M_TRAY,
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
	switch (keycode) {
		case MACRO_R:
			if (record->event.pressed) {
				SEND_STRING(SS_LCTL("r"));
				wait_ms(50);
				SEND_STRING("r");
			}
			return false;
		case M_TRAY:
            if (record->event.pressed) {
                tap_code16(G(KC_B));  // Win + B
                wait_ms(100);         // Pausa para que Windows enfoque el ícono
                tap_code(KC_ENT);     // Enter
            }
            return false;
	}
	return true;
}

enum tap_dance_indexes {
	TD_ESC_BOOT, 
	TD_QUOT_DQUOT
};

void dance_boot_finished(tap_dance_state_t *state, void *user_data) {
	if (state->count == 1) {
		tap_code(KC_ESC);
	} else if (state->count == 2) {
		reset_keyboard(); // <--- Comando nativo de QMK para entrar a Bootloader
	}
}

tap_dance_action_t tap_dance_actions[] = {
	[TD_ESC_BOOT] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_boot_finished, NULL),
	[TD_QUOT_DQUOT] = ACTION_TAP_DANCE_DOUBLE(KC_QUOT, KC_DQUO),
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

	/* BASE
	 * ,-----------------------------------------.                    ,-----------------------------------------.
	 * | ESC* |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  | Bspc |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * | Tab  |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |  `   |   A  |   S  |   D  |   F  |   G  |                    |   H  |   J  |   K  |   L  |   ;  |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |LShift|   Z  |   X  |   C  |   V  |   B  |                    |   N  |   M  |   ,  |   .  |   /  |      |
	 * `---------------------------------------------/           \----------------------------------------------'
	 *        | LCTR | LAlt | LGUI | NUMP |  Enter  /             \  Space   | FUNC | CAPAS| RCTR | RGUI |
	 *        `-----------------------------------'                 '------------------------------------'
	 */
	 [_BASE] = LAYOUT(
        TD(TD_ESC_BOOT), KC_1,    KC_2,    KC_3,        KC_4,   KC_5,                         KC_6,   KC_7,      KC_8,       KC_9,    KC_0,    KC_BSPC,
        KC_TAB,          KC_Q,    KC_W,    KC_E,        KC_R,   KC_T,                         KC_Y,   KC_U,      KC_I,       KC_O,    KC_P,    XXXXXXX,
        KC_GRV,          KC_A,    KC_S,    KC_D,        KC_F,   KC_G,                         KC_H,   KC_J,      KC_K,       KC_L,    KC_SCLN, XXXXXXX,
        KC_LSFT,         KC_Z,    KC_X,    KC_C,        KC_V,   KC_B,   XXXXXXX, KC_MUTE,     KC_N,   KC_M,      KC_COMM,    KC_DOT,  KC_SLSH, XXXXXXX,
                         KC_LCTL, KC_LALT, KC_LGUI, MO(_NUMPAD), KC_ENT,                      KC_SPC, MO(_FUNC), MO(_CAPAS), KC_RCTL, KC_RGUI
    ),

	 /* _LoL (League of Legends / MOBAs)
	 * ,-----------------------------------------.                    ,-----------------------------------------.
	 * | Esc  |  F1  |   2  |  F2  |  F3  |  F4  |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * | Tab  |   Q  |   W  |   E  |   R  |   T  |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |  `   |   A  |   S  |   D  |   F  |   G  |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |  6   |   Z  |   X  |   C  |   V  |   B  |                    |      |      |      |      |      |      |
	 * `-------------------------------------------------/    \-------\-----------------------------------------'
	 *            | MACRO| LAlt |  4   | LCTR |  Space  /      \ TG(0)    |      |      |      |      |
	 *            `------------------------------------'        '-------------------------------------'
	 */
    [_LoL] = LAYOUT(
        KC_ESC,  KC_F1,   KC_2,    KC_F2,   KC_F3,   KC_F4,                                   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_5,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    XXXXXXX, XXXXXXX,               XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                 MACRO_R, KC_LALT, KC_4,    KC_LCTL, KC_SPC,                                  TO(0),   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
    ),
	/* RAISE (Símbolos y Numpad)
	 * ,-----------------------------------------.                    ,-----------------------------------------.
	 * |   %  |   @  |   #  |   {  |   }  |  *   |                    |      |      |   /  |  *   |   -  | Bspc |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |   !  |   <  |   >  |  (   |   )  |   _  |                    |      |   7  |   8  |   9  |   +  |   =  |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |   &  |   \  |   -  |   [  |   ]  |   ?  |                    |      |   4  |   5  |   6  |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |   |  |  ""  |   =  |   :  |  +   |      |                    |      |   1  |   2  |   3  |PEnter|      |
	 * `-------------------------------------------------/    \-------------------------------------------------'
	 *            |      |      |      |      |  한영    /      \          |      |   0  |   .  |      |
	 *            `------------------------------------'        '-------------------------------------'
	 */
	[_NUMPAD] = LAYOUT(
		KC_PERC, KC_AT, 			KC_HASH, KC_LCBR, KC_RCBR, KC_ASTR, 					 XXXXXXX, XXXXXXX, KC_PSLS, KC_PAST, KC_PMNS, KC_BSPC, 
		KC_EXLM, KC_LT, 			KC_GT, 	 KC_LPRN, KC_RPRN, KC_UNDS, 					 XXXXXXX, KC_P7,   KC_P8,   KC_P9,   KC_PPLS, KC_PEQL,
		KC_AMPR, KC_BSLS, 			KC_MINS, KC_LBRC, KC_RBRC, KC_QUES, 					 XXXXXXX, KC_P4,   KC_P5,   KC_P6,   XXXXXXX, XXXXXXX, 
		KC_PIPE, TD(TD_QUOT_DQUOT), KC_EQL,  KC_COLN, KC_PLUS, XXXXXXX, XXXXXXX, 	XXXXXXX, XXXXXXX, KC_P1,   KC_P2,   KC_P3,   KC_PENT, XXXXXXX, 
				 XXXXXXX, 			XXXXXXX, XXXXXXX, XXXXXXX, KC_LNG1, 					 XXXXXXX, XXXXXXX, KC_P0,   KC_PDOT, XXXXXXX),

	/* LOWER (Navegación, Fx y Medios)
	 * ,-----------------------------------------.                    ,-----------------------------------------.
	 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |                    |  F7  |  F8  |  F9  |  F10 |  F11 |  F12 |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |      | Ins  | Pscr | App  |      |      |                    | PgUp | Home |  Up  | End  |      | Bspc |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |      | LAlt | LCtl |LShift|      |      |                    | PgDn | Left | Down |Right | Del  |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |LShift| Undo | Cut  | Copy | Paste|      |                    |      |      |      |      |      |      |
	 * `-----------------------------------------/-------/    \-------\-----------------------------------------'
	 *            | Prev | Next | Play |      |         /      \          |      |      |      |      |
	 *            `------------------------------------'        '-------------------------------------'
	 */
	[_FUNC] = LAYOUT(
		KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,     KC_F6, 						KC_F7,   KC_F8,   KC_F9,   KC_F10,   KC_F11,  KC_F12, 
		XXXXXXX, KC_INS,  KC_PSCR, KC_APP,  XXXXXXX,   XXXXXXX, 						KC_PGUP, KC_HOME, KC_UP,   KC_END,   XXXXXXX, KC_BSPC, 
		XXXXXXX, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,   XXXXXXX, 						KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT,  KC_DEL,  XXXXXXX, 
		KC_LSFT, KC_UNDO, KC_CUT,  KC_COPY, KC_PASTE,  XXXXXXX, XXXXXXX, XXXXXXX, 	XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, 
				 KC_MPRV, KC_MNXT, KC_MPLY, S(KC_F10), M_TRAY, 						XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX
	),

	 /* _CAPAS (Selector de categorías)
     * Fila 1 (Izq + ratón):  Q=Actn | W=Shoot | E=Iso   | R=LoL
     * Fila 2 (Ambas manos):  A=Plat | S=Fight
     */
	[_CAPAS] = LAYOUT(
        XXXXXXX,  XXXXXXX,   XXXXXXX,    	 XXXXXXX,  		  XXXXXXX,   XXXXXXX,                         XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        TO(_LoL), TO(_ARPG), TO(_SHOOTERS),  TO(_ROGUELIKES), TO(_LITE), XXXXXXX,                         XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX,  TO(_METROIDVANIAS), TO(_FIGHTERS), XXXXXXX,  		  XXXXXXX,   XXXXXXX,                         XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX,  XXXXXXX,   XXXXXXX,    	 XXXXXXX,  		  XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                  XXXXXXX,   XXXXXXX,    	 XXXXXXX,  		  XXXXXXX,   XXXXXXX,                         XXXXXXX, XXXXXXX, _______, XXXXXXX, XXXXXXX
    ),

	/* FIGHTERS
	 * ,-----------------------------------------.                    ,-----------------------------------------.
	 * | Esc  |   1  |   2  |  3   |  4   |  5   |                   |   6  |   7  |   8  |   9  |   0  |      |
	 * |------+------+------+------+------+------|                   |------+------+------+------+------+------|
	 * | Tab  |   Q  |   W  |   E  |   R  |   T  |                   |   Y  |   U  |   I  |   O  |   P  |      |
	 * |------+------+------+------+------+------|                   |------+------+------+------+------+------|
	 * |      |   A  |   S  |   D  |   F  |   G  |                   |   H  |   J  |   K  |   L  |   Ñ  |      |
	 * |------+------+------+------+------+------|                   |------+------+------+------+------+------|
	 * |      |   Z  |   X  |   C  |   V  |   B  |                   |   N  |   M  |      |      |      | TG(0)|
	 * `-------------------------------------------------/        \--------------------------------------------'
	 *            |      |  ALT |      | LCTR |  Space  /          \ ENTER  |      |      |      |      |
	 *            `------------------------------------'            '-----------------------------------'
	 */
	[_FIGHTERS] = LAYOUT(
		KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5, 						KC_6,   KC_7,    KC_8,    KC_9,    KC_0,    XXXXXXX, 
		KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T, 						KC_Y,   KC_U,    KC_I,    KC_O,    KC_P,    XXXXXXX, 
		XXXXXXX, KC_A,    KC_S,    KC_D,    KC_F,    KC_G, 						KC_H,   KC_J,    KC_K,    KC_L,    KC_SCLN, XXXXXXX, 
		XXXXXXX, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B, 	XXXXXXX, XXXXXXX, 	KC_N,   KC_M,    XXXXXXX, XXXXXXX, XXXXXXX, TO(0), 
				 XXXXXXX, KC_LALT, XXXXXXX, KC_LCTL, KC_SPC, 				 	KC_ENT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
	),

	/* SHOOTERS
	 * ,-----------------------------------------.                    ,-----------------------------------------.
	 * | ESC  |   1  |   2  |   3  |   4  |   5  |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * | Tab  |   Q  |   W  |   E  |   R  |   T  |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |      |   A  |   S  |   D  |   F  |   G  |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |LShift|   Z  |   X  |   C  |   V  |   B  |                    |      |      |      |      |      |      |
	 * `---------------------------------------------/           \----------------------------------------------'
	 *        |      |  ALT |      | LCRL |  Space  /             \  TG(0)   |      |      |      |      |
	 *        `-----------------------------------'                '-------------------------------------'
	 *
	 */
	[_SHOOTERS] = LAYOUT(
		KC_ESC,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5, 						XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
		KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T, 						XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
		MO(_MENU), KC_A,    KC_S,    KC_D,    KC_F,    KC_G, 						XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
		KC_LSFT,   KC_Z,    KC_X,    KC_C,    KC_V,    KC_B, XXXXXXX, XXXXXXX, 	    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
				   XXXXXXX, KC_LALT, XXXXXXX, KC_LCTL, KC_SPC, 						TO(0), XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
	),

	/* LITE
	 * ,-----------------------------------------.                    ,-----------------------------------------.
	 * | ESC  |      |   2  |      |      |      |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * | TAB  |   Q  |   W  |   E  |   R  |      |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |      |   A  |   S  |   D  |   F  |   G  |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |      |      |      |   C  |      |   B  |                    |      |      |      |      |      |      |
	 * `---------------------------------------------/           \----------------------------------------------'
	 *        | LCTR |  ALT |      | Space|         /             \   TG(0)  |      |      |      |      |
	 *        `-----------------------------------'                '-------------------------------------'
	 */
	[_LITE] = LAYOUT(
		KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5, 							XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
		KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    XXXXXXX, 						XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
		XXXXXXX, KC_A,    KC_S,    KC_D,    KC_F,    KC_G, 							XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
		XXXXXXX, XXXXXXX, XXXXXXX, KC_C,    XXXXXXX, KC_B, 		XXXXXXX, XXXXXXX, 	XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
				 KC_LCTL, KC_LALT, XXXXXXX, KC_SPC,  XXXXXXX, 						TO(0), 	 XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
	),

	/* ARPG
	 * ,-----------------------------------------.                    ,-----------------------------------------.
	 * | ESC  |   1  |   2  |   3  |   4  | F5/F9|                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * | Tab  |   Q  |   W  |   E  |   R  |   T  |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * | MO(9)|   A  |   S  |   D  |   F  |   G  |                    |      |      |      |      |      |      |
	 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
	 * |LShift|   Z  |   X  |   C  |   V  |   B  |                    |      |      |      |      |      |      |
	 * `---------------------------------------------/           \----------------------------------------------'
	 *        |      |  ALT |      | LCRL |  Space  /             \  TG(0)   |      |      |      |      |
	 *        |      |      |      |      |        /               \         |      |      |      |      |
	 *        `-----------------------------------'                 '------------------------------------'
	 *
	 */
	[_ARPG] = LAYOUT(
		KC_ESC,    KC_1,   KC_2,    KC_3, 	 KC_4, 	  KC_5, 						XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
		KC_TAB,    KC_Q,   KC_W,    KC_E, 	 KC_R, 	  KC_T, 						XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
		MO(_MENU), KC_A,   KC_S,    KC_D, 	 KC_F, 	  KC_G, 						XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
		KC_LSFT,   KC_Z,   KC_X,    KC_C, 	 KC_V, 	  KC_B, 	XXXXXXX, XXXXXXX, 	XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
				   KC_ENT, KC_LALT, XXXXXXX, KC_LCTL, KC_SPC, 						TO(0), 	 XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
	),

	/* METROIDVANIAS
	 * ,-----------------------------------------.                    ,-----------------------------------------.
     * | ESC  |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  | Bspc |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * | Tab  |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  | Ent  |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |   A  |   S  |   D  |   F  |   G  |                    |   H  |   J  |   K  |   L  |   ;  | RSft |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |LShift|   Z  |   X  |   C  |   V  |   B  |                    |   N  |   M  |   ,  |   .  |   /  |      |
     * `---------------------------------------------/           \----------------------------------------------'
     *        |      | LAlt |      | LCTL |  Space  /             \  Space   | RCTL | Ent  | RALT | TO(0)|
     *        `-----------------------------------'                 '------------------------------------'
     */
	[_METROIDVANIAS] = LAYOUT(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                                    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_BSPC,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                                    KC_Y,    KC_U,    KC_UP,   KC_O,    KC_P,    KC_ENT,
        XXXXXXX, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                                    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_RSFT,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    XXXXXXX, XXXXXXX,               KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, XXXXXXX,
                 XXXXXXX, KC_LALT, XXXXXXX, KC_LCTL, KC_SPC,                                  KC_SPC,  KC_RCTL, KC_ENT,  KC_RALT, TO(0)
    ),
    /* _ROGUELIKES
     * ,-----------------------------------------.
     * | ESC  |   1  |   2  |   3  |   4  |      |
     * |------+------+------+------+------+------|
     * | Tab  |   Q  |   W  |   E  |   R  |      |
     * |------+------+------+------+------+------|
     * | MENU |   A  |   S  |   D  |   F  |   G  |
     * |------+------+------+------+------+------|
     * |LShift|      |      |   C  |      |   B  |
     * `---------------------------------------------/           \--------
     *        | LCTL | LAlt |      | Space|         /             \ TO(0)
     *        `-----------------------------------'                 '-----
     */
    [_ROGUELIKES] = LAYOUT(
        KC_ESC,    KC_1,    KC_2,    KC_3,    KC_4,    XXXXXXX,                               XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    XXXXXXX,                               XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        MO(_MENU), KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_LSFT,   XXXXXXX, XXXXXXX, KC_C,    XXXXXXX, KC_B,    XXXXXXX, XXXXXXX,             XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                   KC_LCTL, KC_LALT, XXXXXXX, KC_SPC,  XXXXXXX,                               TO(0),   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
    ),
	/* _MENU (Subcapa compartida de teclas derechas para _ACTN, _SHOOT e _ISO)
     * ,-----------------------------------------.
     * | ESC  |   6  |   7  |   8  |  F5  |  F9  |
     * |------+------+------+------+------+------|
     * | Bspc |  ENT |   P  |   Y  |   U  |   O  |
     * |------+------+------+------+------+------|
     * |  ___ |      |   L  |   H  |   J  |   K  |
     * |------+------+------+------+------+------|
     * |      |   9  |   0  |   N  |   ,  |   .  |
     * `---------------------------------------------/
     *        |      |      |      |   I  |   M     /
     *        `-----------------------------------'
     */
    [_MENU] = LAYOUT(
        KC_ESC,  KC_6,    KC_7,    KC_8,    KC_F5,   KC_F9,                                   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_BSPC, KC_ENT,  KC_P,    KC_Y,    KC_U,    KC_O,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        _______, XXXXXXX, KC_L,    KC_H,    KC_J,    KC_K,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, KC_9,    KC_0,    KC_N,    KC_COMM, KC_DOT,  XXXXXXX, XXXXXXX,               XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                 XXXXXXX, XXXXXXX, XXXXXXX, KC_I,    KC_M,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
    )
};

	
// Comportamiento nativo de perillas
bool encoder_update_user(uint8_t index, bool clockwise) {
	if (index == 0) {
		// Perilla Izquierda: Brillo
		tap_code(clockwise ? KC_BRIU : KC_BRID);
	} else if (index == 1) {
		// Perilla Derecha: Volumen
		tap_code(clockwise ? KC_VOLU : KC_VOLD);
	}
	return false;
}

#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t index) {
	if (is_keyboard_master()) {
		return OLED_ROTATION_270; // Izquierda en vertical (hacia ti)
	}
	return OLED_ROTATION_270;
}

// Renderizado del lado izquierdo (Interfaz con tus capas personalizadas)
static void render_status(void) {

	uint8_t layer = get_highest_layer(layer_state);
	// 1. Estado de Mods / Base
	oled_write_P(PSTR("Mode:"), false);
	//oled_write_ln_P(PSTR("DEF"), false);
	switch (layer) {
		case _BASE:
		case _NUMPAD:
		case _FUNC:
			oled_write_ln_P(PSTR("Write"), false);
			break;
		case _CAPAS:
		case _MENU:
			oled_write_ln_P(PSTR("Menu"), false);
			break;
		case _FIGHTERS:
		case _SHOOTERS:
		case _LITE: 
		case _ARPG:  
		case _METROIDVANIAS: 
		case _ROGUELIKES:
		case _LoL:
			oled_write_ln_P(PSTR("Game"), false);
			break;
		default:
			oled_write_ln_P(PSTR("Undef"), false);
			break;
	}

	// 2. Título de Capa
	oled_write_P(PSTR("\nLAYER\n"), false);

	// 3. Nombres de tus Capas Reales
	switch (layer) {
        case _BASE:   		 	 oled_write_ln_P(PSTR("Base"),   false); break;
        case _NUMPAD: 		 	 oled_write_ln_P(PSTR("Nump"),   false); break;
        case _FUNC:   		 	 oled_write_ln_P(PSTR("Func"),   false); break;
        case _CAPAS:  		 	 oled_write_ln_P(PSTR("Capas"),  false); break;
        case _ARPG:   		 	 oled_write_ln_P(PSTR("ARPG"),   false); break;
        case _LITE:					 oled_write_ln_P(PSTR("Lite"),   false); break;
        case _SHOOTERS:  	 	 oled_write_ln_P(PSTR("Shoot"),  false); break;
        case _METROIDVANIAS: oled_write_ln_P(PSTR("Metros"), false); break;
        case _FIGHTERS:  	 	 oled_write_ln_P(PSTR("Fight"),  false); break;
        case _ROGUELIKES:    oled_write_ln_P(PSTR("Rogue"),  false); break;
        case _LoL:    		 	 oled_write_ln_P(PSTR("LoL"),    false); break;
        case _MENU:   		 	 oled_write_ln_P(PSTR("Menu"),   false); break;
        default:      		 	 oled_write_ln_P(PSTR("Undef"),  false); break;
	}
}

// Función principal que asigna qué dibujar a cada lado
bool oled_task_user(void) {
	if (is_keyboard_master()) {
		render_status(); // Lado principal/izquierdo
	} else {
		oled_set_cursor(0, 1);
		oled_write_P(PSTR("\\--/\n"), false);
		oled_write_P(PSTR(" >< \n"), false);
		oled_write_P(PSTR("/--\\\n"), false);

		oled_set_cursor(0, 5);
		oled_write_P(PSTR("EKKO"), false);

		oled_set_cursor(0, 7);
		oled_write_P(PSTR("ZDrv"), false);
	}
	return false;
}

#endif
