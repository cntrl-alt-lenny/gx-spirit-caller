#include "game/types.h"
extern int DwcBackup_ReadBytes(u32 source, u32 size, void *address);
extern u32 gDwcBackupWifiAddress;

int DWCi_BACKUPlInit(unsigned short *p) {
    if (DwcBackup_ReadBytes(0x20, 0x20, p) == 0) {
        return 0;
    }
    gDwcBackupWifiAddress = (*p << 3) - 0x400;
    return 1;
}
