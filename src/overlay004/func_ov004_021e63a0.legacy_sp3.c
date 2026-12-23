#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_02209378[];
extern const UiPointColumn data_ov004_0220937a[];

void func_ov004_021e63a0(void) {
    int id = data_ov004_02293b20->cursor <= 0xb ? 0x44 : 0x45;

    func_ov004_021fe828(0, id, func_ov004_021fe478(data_ov004_02293b20->cursorSprite, 0));
    func_ov004_021fe1b0(data_ov004_02293b20->cursorSprite, -1, 2);
    func_ov004_021fe224(data_ov004_02293b20->cursorSprite, -1,
                        data_ov004_02209378[data_ov004_02293b20->cursor][0],
                        data_ov004_0220937a[data_ov004_02293b20->cursor][0]);
}
