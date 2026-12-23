#include "ov004_wifi.h"

#define REPEAT_DELAY 40
#define REPEAT_INTERVAL 7

/* Lights the key under the stylus as long as it is the one first touched, and
  * repeats the delete key. The code has each of the two endings once and jumps
 * to them from all three loops. Endings written out in the loops, or loops in
 * an inline function that returns which ending applies, give other code, so
 * the gotos stay. */
void func_ov004_021e4e90(void) {
    UiRect rect;
    int i;
    const UiPoint *size;
    const UiPoint *corner;

    if (func_ov004_021ffa5c(&data_ov004_022097f0)) {
        for (i = 0; i < KEYBOARD_CHAR_KEYS; i++) {
            func_ov004_021ff2b0(&data_ov004_02208e0c[i], &data_ov004_02208dc0, &rect);
            if (func_ov004_021ffa5c(&rect)) {
                if (data_ov004_022938bc->touchedKey != i) {
                    goto none;
                }
                func_ov004_021e4e3c(i);
                goto released;
            }
        }
        size = data_ov004_02208e04;
        corner = data_ov004_02208df4;
        for (i = KEY_SPACE - KEY_CAPS; i < KEYBOARD_FUNCTION_KEYS; i++, size++, corner++) {
            func_ov004_021ff2b0(corner, size, &rect);
            if (func_ov004_021ffa5c(&rect)) {
                if (data_ov004_022938bc->touchedKey != i + KEY_CAPS) {
                    goto none;
                }
                func_ov004_021e4e3c(i + KEY_CAPS);
                if (i != KEY_DELETE - KEY_CAPS) {
                    return;
                }
                data_ov004_022938bc->heldFrames++;
                if (data_ov004_022938bc->heldFrames < REPEAT_DELAY) {
                    return;
                }
                if (!data_ov004_022938bc->canDelete) {
                    func_ov004_021f8988(9);
                    data_ov004_022938bc->touchedKey = -1;
                    return;
                }
                data_ov004_022938bc->typed = TYPED_DELETE;
                data_ov004_022938bc->heldFrames -= REPEAT_INTERVAL;
                return;
            }
        }
        for (i = 0; i < KEYBOARD_BUTTONS; i++) {
            func_ov004_021ff2b0(&data_ov004_02208de4[i], &data_ov004_02208dbc, &rect);
            if (func_ov004_021ffa5c(&rect)) {
                if (data_ov004_022938bc->touchedKey != i + KEY_BUTTONS) {
                    goto none;
                }
                func_ov004_021e4e3c(i + KEY_BUTTONS);
                goto released;
            }
        }
    }
none:
    func_ov004_021e4e3c(-1);
released:
    data_ov004_022938bc->heldFrames = 0;
}
