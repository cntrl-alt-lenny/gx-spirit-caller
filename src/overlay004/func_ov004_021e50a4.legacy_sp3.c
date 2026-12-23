#include "ov004_wifi.h"

#define REPEAT_DELAY 40
#define REPEAT_INTERVAL 7

/* Lights the key under the stylus as long as it is the one first touched, and
  * repeats the delete key. The code has each of the two endings once and jumps
 * to them from all three loops. Endings written out in the loops, or loops in
 * an inline function that returns which ending applies, give other code, so
 * the gotos stay. */
void func_ov004_021e50a4(void) {
    UiRect rect;
    int i;
    const UiPoint *size;
    const UiPoint *corner;

    if (func_ov004_021ffcbc(&data_ov004_02209a50)) {
        for (i = 0; i < KEYBOARD_CHAR_KEYS; i++) {
            func_ov004_021ff510(&data_ov004_0220906c[i], &data_ov004_02209020, &rect);
            if (func_ov004_021ffcbc(&rect)) {
                if (data_ov004_02293b1c->touchedKey != i) {
                    goto none;
                }
                func_ov004_021e5050(i);
                goto released;
            }
        }
        size = data_ov004_02209064;
        corner = data_ov004_02209054;
        for (i = KEY_SPACE - KEY_CAPS; i < KEYBOARD_FUNCTION_KEYS; i++, size++, corner++) {
            func_ov004_021ff510(corner, size, &rect);
            if (func_ov004_021ffcbc(&rect)) {
                if (data_ov004_02293b1c->touchedKey != i + KEY_CAPS) {
                    goto none;
                }
                func_ov004_021e5050(i + KEY_CAPS);
                if (i != KEY_DELETE - KEY_CAPS) {
                    return;
                }
                data_ov004_02293b1c->heldFrames++;
                if (data_ov004_02293b1c->heldFrames < REPEAT_DELAY) {
                    return;
                }
                if (!data_ov004_02293b1c->canDelete) {
                    func_ov004_021f8be8(9);
                    data_ov004_02293b1c->touchedKey = -1;
                    return;
                }
                data_ov004_02293b1c->typed = TYPED_DELETE;
                data_ov004_02293b1c->heldFrames -= REPEAT_INTERVAL;
                return;
            }
        }
        for (i = 0; i < KEYBOARD_BUTTONS; i++) {
            func_ov004_021ff510(&data_ov004_02209044[i], &data_ov004_0220901c, &rect);
            if (func_ov004_021ffcbc(&rect)) {
                if (data_ov004_02293b1c->touchedKey != i + KEY_BUTTONS) {
                    goto none;
                }
                func_ov004_021e5050(i + KEY_BUTTONS);
                goto released;
            }
        }
    }
none:
    func_ov004_021e5050(-1);
released:
    data_ov004_02293b1c->heldFrames = 0;
}
