#include "../game/dwc_backup.h"
#include "../game/dwc_backup_wifi.h"

char *DWCi_BACKUPlGetWifi(void) {
    return (char *)gDwcBackupWifiInfo;
}
