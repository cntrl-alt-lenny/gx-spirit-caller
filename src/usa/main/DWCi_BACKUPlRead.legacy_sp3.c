#include "../game/dwc_backup.h"
#include "../game/pxi_callbacks.h"
#include "game/types.h"
extern u32 gDwcBackupWifiAddress;

int DWCi_BACKUPlRead(void *arg) {
    return DwcBackup_ReadBytes(gDwcBackupWifiAddress, 0x400, arg) != 0;
}
