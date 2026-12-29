#include "../game/dwc_backup.h"
#include "../game/dwc_backup_wifi.h"
/* DWCi_BACKUPlSetWiFi: copy 14 bytes to gDwcBackupWifiInfo. */

void DWCi_BACKUPlSetWiFi(const unsigned char *owner) {
    MI_CpuCopyBytes(owner, gDwcBackupWifiInfo, 0xe);
}
