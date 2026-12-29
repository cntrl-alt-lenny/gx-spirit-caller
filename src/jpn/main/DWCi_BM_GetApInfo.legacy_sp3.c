#include "../game/dwc_backup_data.h"
#include "../game/dwc_backup.h"
#include "../game/pxi_callbacks.h"
#include "game/types.h"
/* DWCi_BM_GetApInfo: sibling of DWCi_BACKUPlRead (LIT=0x300). */

int DWCi_BM_GetApInfo(void *arg) {
    return DwcBackup_ReadBytes(gDwcBackupWifiAddress, 0x300, arg) != 0;
}
