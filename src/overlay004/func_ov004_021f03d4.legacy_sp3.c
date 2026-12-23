#include "ov004_wifi.h"

extern unsigned char data_ov004_022095e0[];

void func_ov004_021f03d4(void) {
    int slot = data_ov004_022095e0[data_ov004_02293bc4 - 0xb];

    func_ov004_021f7178(data_ov004_02293bd4->palettes[1], slot, slot);
}
