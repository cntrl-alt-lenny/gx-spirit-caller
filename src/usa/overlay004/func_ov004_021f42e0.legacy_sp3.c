#include "ov004_wifi.h"

extern const UiPoint data_ov004_022094bc[2 * SLOT_COUNT];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_022094be[2 * SLOT_COUNT];

void func_ov004_021f42e0(void) {
    int i = data_ov004_02293990 - 4;

    func_ov004_021fe5c8(0, 0x32, func_ov004_021fe218(data_ov004_02293994->eraseButtons[i], 0));
    func_ov004_021fdfc4(data_ov004_02293994->eraseButtons[i], -1,
                        data_ov004_022094bc[i + SLOT_COUNT].x, data_ov004_022094be[i + SLOT_COUNT][0]);
    func_ov004_021fdf50(data_ov004_02293994->eraseButtons[i], -1, 3);
}
