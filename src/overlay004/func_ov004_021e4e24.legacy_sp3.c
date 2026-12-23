#include "ov004_setup_keyboard.h"

/* What each key types in each layout. */
extern const u8 *data_ov004_0220a654[KEYBOARD_LAYOUTS];
/* What the function keys and the buttons type. */
extern const u8 data_ov004_0220903c[KEYBOARD_FUNCTION_KEYS];
extern const u8 data_ov004_02209010[KEYBOARD_BUTTONS];

/* Works the keyboard with the console's buttons. */
void func_ov004_021e4e24(void) {
    if (func_ov004_021ffd4c(UI_KEY_LEFT)) {
        func_ov004_021e44b0(0);
    }
    if (func_ov004_021ffd4c(UI_KEY_UP)) {
        func_ov004_021e44b0(1);
    }
    if (func_ov004_021ffd4c(UI_KEY_RIGHT)) {
        func_ov004_021e44b0(2);
    }
    if (func_ov004_021ffd4c(UI_KEY_DOWN)) {
        func_ov004_021e44b0(3);
    }
    if (func_ov004_021ffd70(UI_KEY_A)) {
        int key = data_ov004_02293b1c->selectedKey;

        if (key < KEYBOARD_CHAR_KEYS) {
            if (!data_ov004_02293b1c->canType) {
                func_ov004_021f8be8(9);
                return;
            }
            data_ov004_02293b1c->typed = data_ov004_0220a654[data_ov004_02293b1c->layout][key];
            if (data_ov004_02293b1c->layout == KEYBOARD_SHIFTED) {
                func_ov004_021e4aec(KEYBOARD_PLAIN);
            }
            return;
        } else if (key - KEYBOARD_CHAR_KEYS < KEYBOARD_FUNCTION_KEYS) {
            switch (key - KEYBOARD_CHAR_KEYS) {
            case KEY_CAPS - KEYBOARD_CHAR_KEYS:
                func_ov004_021e52e0();
                return;
            case KEY_SHIFT - KEYBOARD_CHAR_KEYS:
                func_ov004_021e52a8();
                return;
            case KEY_SPACE - KEYBOARD_CHAR_KEYS:
                if (!data_ov004_02293b1c->canType) {
                    func_ov004_021f8be8(9);
                    return;
                }
                break;
            case KEY_DELETE - KEYBOARD_CHAR_KEYS:
                if (!data_ov004_02293b1c->canDelete) {
                    func_ov004_021f8be8(9);
                    return;
                }
                break;
            }
            if (data_ov004_02293b1c->layout == KEYBOARD_SHIFTED) {
                func_ov004_021e4aec(KEYBOARD_PLAIN);
            }
            data_ov004_02293b1c->typed = data_ov004_0220903c[key - KEYBOARD_CHAR_KEYS];
            return;
        } else {
            data_ov004_02293b1c->typed = data_ov004_02209010[key - KEY_BUTTONS];
        }
    }
    if (func_ov004_021ffd4c(UI_KEY_B)) {
        if (!data_ov004_02293b1c->canDelete) {
            if (data_ov004_02293b1c->refused) {
                return;
            }
            func_ov004_021f8be8(9);
            data_ov004_02293b1c->refused = 1;
            return;
        }
        data_ov004_02293b1c->typed = TYPED_DELETE;
    } else if (func_ov004_021ffd28(UI_KEY_B)) {
        data_ov004_02293b1c->refused = 0;
    }
    if (func_ov004_021ffd70(UI_KEY_X)) {
        func_ov004_021e52e0();
    }
    if (func_ov004_021ffd70(UI_KEY_Y)) {
        func_ov004_021e52a8();
    }
}
