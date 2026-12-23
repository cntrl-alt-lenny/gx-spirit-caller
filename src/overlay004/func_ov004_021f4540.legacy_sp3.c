#include "ov004_wifi.h"

extern const UiPoint data_ov004_0220971c[2 * SLOT_COUNT];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_0220971e[2 * SLOT_COUNT];

void func_ov004_021f4540(void) {
    int i = data_ov004_02293bf0 - 4;

    func_ov004_021fe828(0, 0x32, func_ov004_021fe478(data_ov004_02293bf4->eraseButtons[i], 0));
    func_ov004_021fe224(data_ov004_02293bf4->eraseButtons[i], -1,
                        data_ov004_0220971c[i + SLOT_COUNT].x, data_ov004_0220971e[i + SLOT_COUNT][0]);
    func_ov004_021fe1b0(data_ov004_02293bf4->eraseButtons[i], -1, 3);
}
