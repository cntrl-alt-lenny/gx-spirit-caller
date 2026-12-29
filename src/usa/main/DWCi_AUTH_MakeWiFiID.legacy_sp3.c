#include "../game/dwc_backup_wifi.h"
#include "../game/dwc_backup.h"
#include "../game/dwc_session.h"

int DWCi_AUTH_MakeWiFiID(void *arg) {
    DwcConsoleId ids;
    if (DWCi_AUTH_GetNewWiFiInfo(&ids) == 0) {
        return 0;
    }
    return DWCi_BM_SetWiFiInfo(&ids, arg) != 0;
}
