#include "ov004_wifi.h"

extern const UiPoint data_ov004_02208ec8[];
extern const UiPoint data_ov004_02208eca[];

void func_ov004_021e4720(void) {
    int tile;

    switch (data_ov004_022938bc->selectedKey) {
    case 0x2f:
        tile = 0x42;
        break;
    case 0x30:
        tile = 0x41;
        break;
    case 0x31:
        tile = 0x43;
        break;
    case 0x32:
        tile = 0x41;
        break;
    case 0x33:
    case 0x34:
        tile = 0x45;
        break;
    default:
        tile = 0x40;
        break;
    }

    func_ov004_021fe5c8(0, tile, func_ov004_021fe218(data_ov004_022938bc->cursor, 0));
    func_ov004_021fdf50(data_ov004_022938bc->cursor, -1, 2);
    func_ov004_021fdfc4(data_ov004_022938bc->cursor, -1,
                        data_ov004_02208ec8[data_ov004_022938bc->selectedKey].x,
                        data_ov004_02208eca[data_ov004_022938bc->selectedKey].x);
}
