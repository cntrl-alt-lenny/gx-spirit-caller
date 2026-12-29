#include "../game/dwc_backup_data.h"
#include "../game/dwc_backup.h"
#include "../game/pxi_callbacks.h"
#include "game/types.h"

int DWCi_BACKUPlInit(unsigned short *p) {
    if (DwcBackup_ReadBytes(0x20, 0x20, p) == 0) {
        return 0;
    }
    gDwcBackupWifiAddress = (*p << 3) - 0x400;
    return 1;
}
