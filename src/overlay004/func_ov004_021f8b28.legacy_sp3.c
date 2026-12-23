#include "ov004_wifi.h"

extern void MATHi_CRC16InitTableRev(unsigned short *table, unsigned int polynomial);
extern int DWCi_BACKUPlRead(void *settings);

void func_ov004_021f8b28(void) {
    data_ov004_02293c30 = func_ov004_021ff9a0(0x6f8, 0x20);
    MATHi_CRC16InitTableRev(data_ov004_02293c30->crcTable, 0xa001);
    DWCi_BACKUPlRead(data_ov004_02293c30);
}
