#include "ov004_wifi.h"

extern const UiPoint data_ov004_02209128[];
extern const UiPoint data_ov004_0220912a[];

void func_ov004_021e4934(void) {
    int tile;

    switch (data_ov004_02293b1c->selectedKey) {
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

    func_ov004_021fe828(0, tile, func_ov004_021fe478(data_ov004_02293b1c->cursor, 0));
    func_ov004_021fe1b0(data_ov004_02293b1c->cursor, -1, 2);
    func_ov004_021fe224(data_ov004_02293b1c->cursor, -1,
                        data_ov004_02209128[data_ov004_02293b1c->selectedKey].x,
                        data_ov004_0220912a[data_ov004_02293b1c->selectedKey].x);
}
