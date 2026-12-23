#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_02209118[];
extern const UiPointColumn data_ov004_0220911a[];

void func_ov004_021e618c(void) {
    int id = data_ov004_022938c0->cursor <= 0xb ? 0x44 : 0x45;

    func_ov004_021fe5c8(0, id, func_ov004_021fe218(data_ov004_022938c0->cursorSprite, 0));
    func_ov004_021fdf50(data_ov004_022938c0->cursorSprite, -1, 2);
    func_ov004_021fdfc4(data_ov004_022938c0->cursorSprite, -1,
                        data_ov004_02209118[data_ov004_022938c0->cursor][0],
                        data_ov004_0220911a[data_ov004_022938c0->cursor][0]);
}
