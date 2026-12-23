#include "ov004_wifi.h"

extern void MATHi_CRC16InitTableRev(unsigned short *table, unsigned int polynomial);
extern int DWCi_BACKUPlRead(void *settings);

void func_ov004_021f88c8(void) {
    data_ov004_022939d0 = func_ov004_021ff740(0x6f8, 0x20);
    MATHi_CRC16InitTableRev(data_ov004_022939d0->crcTable, 0xa001);
    DWCi_BACKUPlRead(data_ov004_022939d0);
}
