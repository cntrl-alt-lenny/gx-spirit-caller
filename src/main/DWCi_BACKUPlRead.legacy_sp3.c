#include "game/types.h"
extern u32 gDwcBackupWifiAddress;
extern int DwcBackup_ReadBytes(u32 source, u32 size, void *address);

int DWCi_BACKUPlRead(void *arg) {
    return DwcBackup_ReadBytes(gDwcBackupWifiAddress, 0x400, arg) != 0;
}
