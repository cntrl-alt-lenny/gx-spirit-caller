#include "game/dwc_backup_data.h"
#include "game/dwc_backup.h"
#include "game/pxi_callbacks.h"
#include "game/types.h"

/* Reads the first three pages (0x300 bytes) of the Wi-Fi settings from the backup memory; 1 on
 * success. */
int DWCi_BM_GetApInfo(void *arg) {
    return DwcBackup_ReadBytes(gDwcBackupWifiAddress, 0x300, arg) != 0;
}
