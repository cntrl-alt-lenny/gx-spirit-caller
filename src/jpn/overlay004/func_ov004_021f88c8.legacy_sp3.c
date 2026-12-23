#include "ov004_wifi.h"

extern void func_020a6764(unsigned short *table, unsigned int polynomial);
extern int func_02044460(void *settings);

void func_ov004_021f88c8(void) {
    data_ov004_022939d0 = func_ov004_021ff740(0x6f8, 0x20);
    func_020a6764(data_ov004_022939d0->crcTable, 0xa001);
    func_02044460(data_ov004_022939d0);
}
