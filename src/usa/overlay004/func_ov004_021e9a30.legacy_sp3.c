#include "ov004_wifi.h"

extern unsigned char data_ov004_0229390c;
extern void *data_ov004_02293914;
extern unsigned char data_ov004_022091e0[];

void func_ov004_021e9a30(void) {
    int slot = data_ov004_022091e0[data_ov004_0229390c];

    func_ov004_021f6f18(data_ov004_02293914, slot, slot);
}
