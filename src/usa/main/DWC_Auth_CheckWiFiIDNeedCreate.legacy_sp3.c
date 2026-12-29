/* DWC_Auth_CheckWiFiIDNeedCreate: 1 if the console has no user ID yet, neither one in use nor a new
 * one. */
#include "../game/dwc_backup.h"
#include "../game/dwc_session.h"

extern void DWCi_BM_GetWiFiInfo(DwcConsoleId *id);

int DWC_Auth_CheckWiFiIDNeedCreate(void) {
    DwcConsoleId id;

    DWCi_BM_GetWiFiInfo(&id);
    if (id.newUserId == 0) {
        if (id.userId == 0) {
            return 1;
        }
    }
    return 0;
}
