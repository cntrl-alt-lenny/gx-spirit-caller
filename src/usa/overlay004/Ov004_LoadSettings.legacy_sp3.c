#include "ov004_wifi.h"

#define CRC16_POLYNOMIAL 0xa001

extern void MATHi_CRC16InitTableRev(u16 *table, u32 polynomial);
extern int DWCi_BACKUPlRead(void *settings);

void Ov004_LoadSettings(void) {
    gOv004_Settings = Ov004_AllocMemory(sizeof(WirelessSettings), 0x20);
    MATHi_CRC16InitTableRev(gOv004_Settings->crcTable, CRC16_POLYNOMIAL);
    DWCi_BACKUPlRead(gOv004_Settings);
}
