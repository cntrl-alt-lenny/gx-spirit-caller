/* func_ov004_021e6588: button input for the on-screen number pad. The D-pad
 * moves the cursor, A presses the key under it (keys that are switched off
 * only make the error sound) and B deletes the last character. */

#include "ov004_wifi.h"

extern const u8 data_ov004_02209080[];
extern const u8 data_ov004_02209084[];
extern const u8 data_ov004_022090c8[];

void func_ov004_021e6588(void) {
    if (func_ov004_021ffaec(0x20)) {
        func_ov004_021e60b8(0);
    }
    if (func_ov004_021ffaec(0x40)) {
        func_ov004_021e60b8(1);
    }
    if (func_ov004_021ffaec(0x10)) {
        func_ov004_021e60b8(2);
    }
    if (func_ov004_021ffaec(0x80)) {
        func_ov004_021e60b8(3);
    }

    if (func_ov004_021ffb10(1)) {
        int key = data_ov004_022938c0->cursor;

        if (key < 10) {
            if (data_ov004_022938c0->canType) {
                data_ov004_022938c0->typed = data_ov004_022090c8[key];
                return;
            }
            func_ov004_021f8988(9);
            return;
        }
        if (key - 10 < 2) {
            if ((key - 10 == 0 && !data_ov004_022938c0->canDelete) ||
                (key - 10 == 1 && !data_ov004_022938c0->canConfirm)) {
                func_ov004_021f8988(9);
                return;
            }
            data_ov004_022938c0->typed = data_ov004_02209084[key - 10];
            return;
        }
        data_ov004_022938c0->typed = data_ov004_02209080[key - 12];
    }

    if (func_ov004_021ffaec(2)) {
        if (!data_ov004_022938c0->canDelete) {
            if (data_ov004_022938c0->deleteHeld) {
                return;
            }
            func_ov004_021f8988(9);
            data_ov004_022938c0->deleteHeld = 1;
            return;
        }
        data_ov004_022938c0->typed = 0x10;
        return;
    }
    if (func_ov004_021ffac8(2)) {
        data_ov004_022938c0->deleteHeld = 0;
    }
}
