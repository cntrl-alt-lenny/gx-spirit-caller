#include "ov004_wifi.h"

extern unsigned char data_ov004_02209380[];

void func_ov004_021f0174(void) {
    int slot = data_ov004_02209380[data_ov004_02293964 - 0xb];

    func_ov004_021f6f18(data_ov004_02293974->palettes[1], slot, slot);
}
