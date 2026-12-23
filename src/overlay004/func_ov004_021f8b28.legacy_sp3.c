#include "ov004_wifi.h"

extern void func_020a6858(unsigned short *table, unsigned int polynomial);
extern int func_020444b0(void *settings);

void func_ov004_021f8b28(void) {
    data_ov004_02293c30 = func_ov004_021ff9a0(0x6f8, 0x20);
    func_020a6858(data_ov004_02293c30->crcTable, 0xa001);
    func_020444b0(data_ov004_02293c30);
}
