#include "ov004_setup_profile.h"
#include "ov004_setup_slots.h"

/* Cells of a connection's sprite by what it is set up as; the last one is for
 * an empty slot. */
extern const u8 data_ov004_022096f0[4];
/* Corners of the three connections, then of their erase buttons. */
extern const UiPoint data_ov004_0220971c[2 * SLOT_COUNT];
extern const UiPointColumn data_ov004_0220971e[2 * SLOT_COUNT];     /* their y */

/* The question's answer: 1 yes, 0 no, else still open. */
extern int func_ov004_021fa838(void);
extern void func_ov004_021fa84c(void);
extern void func_ov004_021f4398(void);

/* Erases a connection once the player has said yes. */
void func_ov004_021f43c8(void) {
    int slot = data_ov004_02293bf0 - SLOT_CURSOR_ERASE;

    switch (func_ov004_021fa838()) {
    case 1:
        func_ov004_021f8be8(0xe);
        func_ov004_021f8254(slot);
        func_ov004_021fe828(0, data_ov004_022096f0[3],
                            func_ov004_021fe478(data_ov004_02293bf4->slots[slot], 0));
        func_ov004_021fe224(data_ov004_02293bf4->slots[slot], -1, data_ov004_0220971c[slot].x,
                            data_ov004_0220971e[slot][0]);
        func_ov004_021fe1b0(data_ov004_02293bf4->slots[slot], -1, 3);
        func_ov004_021fe484(data_ov004_02293bf4->eraseButtons[slot]);
        data_ov004_02293bf4->eraseButtons[slot] = 0;
        break;
    case 0:
        func_ov004_021f8be8(7);
        func_ov004_021fe828(0, 0x11, func_ov004_021fe478(data_ov004_02293bf4->eraseButtons[slot], 0));
        func_ov004_021fe224(data_ov004_02293bf4->eraseButtons[slot], -1,
                            data_ov004_0220971c[slot + SLOT_COUNT].x,
                            data_ov004_0220971e[slot + SLOT_COUNT][0]);
        func_ov004_021fe1b0(data_ov004_02293bf4->eraseButtons[slot], -1, 3);
        break;
    default:
        return;
    }
    func_ov004_021fa84c();
    func_ov004_021e7958(func_ov004_021f4398);
}
