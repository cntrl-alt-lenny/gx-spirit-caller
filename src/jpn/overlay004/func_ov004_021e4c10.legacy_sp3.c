#include "ov004_wifi.h"

extern const u8 *data_ov004_0220a3f4[KEYBOARD_LAYOUTS];
/* What the function keys and the buttons type. */
extern const u8 data_ov004_02208ddc[KEYBOARD_FUNCTION_KEYS];
extern const u8 data_ov004_02208db0[KEYBOARD_BUTTONS];

/* Works the keyboard with the console's buttons. */
void func_ov004_021e4c10(void) {
    if (func_ov004_021ffaec(UI_KEY_LEFT)) {
        func_ov004_021e429c(0);
    }
    if (func_ov004_021ffaec(UI_KEY_UP)) {
        func_ov004_021e429c(1);
    }
    if (func_ov004_021ffaec(UI_KEY_RIGHT)) {
        func_ov004_021e429c(2);
    }
    if (func_ov004_021ffaec(UI_KEY_DOWN)) {
        func_ov004_021e429c(3);
    }
    if (func_ov004_021ffb10(UI_KEY_A)) {
        int key = data_ov004_022938bc->selectedKey;

        if (key < KEYBOARD_CHAR_KEYS) {
            if (!data_ov004_022938bc->canType) {
                func_ov004_021f8988(9);
                return;
            }
            data_ov004_022938bc->typed = data_ov004_0220a3f4[data_ov004_022938bc->layout][key];
            if (data_ov004_022938bc->layout == KEYBOARD_SHIFTED) {
                func_ov004_021e48d8(KEYBOARD_PLAIN);
            }
            return;
        } else if (key - KEYBOARD_CHAR_KEYS < KEYBOARD_FUNCTION_KEYS) {
            switch (key - KEYBOARD_CHAR_KEYS) {
            case KEY_CAPS - KEYBOARD_CHAR_KEYS:
                func_ov004_021e50cc();
                return;
            case KEY_SHIFT - KEYBOARD_CHAR_KEYS:
                func_ov004_021e5094();
                return;
            case KEY_SPACE - KEYBOARD_CHAR_KEYS:
                if (!data_ov004_022938bc->canType) {
                    func_ov004_021f8988(9);
                    return;
                }
                break;
            case KEY_DELETE - KEYBOARD_CHAR_KEYS:
                if (!data_ov004_022938bc->canDelete) {
                    func_ov004_021f8988(9);
                    return;
                }
                break;
            }
            if (data_ov004_022938bc->layout == KEYBOARD_SHIFTED) {
                func_ov004_021e48d8(KEYBOARD_PLAIN);
            }
            data_ov004_022938bc->typed = data_ov004_02208ddc[key - KEYBOARD_CHAR_KEYS];
            return;
        } else {
            data_ov004_022938bc->typed = data_ov004_02208db0[key - KEY_BUTTONS];
        }
    }
    if (func_ov004_021ffaec(UI_KEY_B)) {
        if (!data_ov004_022938bc->canDelete) {
            if (data_ov004_022938bc->refused) {
                return;
            }
            func_ov004_021f8988(9);
            data_ov004_022938bc->refused = 1;
            return;
        }
        data_ov004_022938bc->typed = TYPED_DELETE;
    } else if (func_ov004_021ffac8(UI_KEY_B)) {
        data_ov004_022938bc->refused = 0;
    }
    if (func_ov004_021ffb10(UI_KEY_X)) {
        func_ov004_021e50cc();
    }
    if (func_ov004_021ffb10(UI_KEY_Y)) {
        func_ov004_021e5094();
    }
}
