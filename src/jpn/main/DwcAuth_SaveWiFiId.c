#include "../game/dwc_http.h"

struct DwcConsoleId;
struct DwcBackupPage;
extern int DWCi_BM_SetWiFiInfo(struct DwcConsoleId *info, struct DwcBackupPage *page);

/* Makes the temporary user ID of `info` the user ID and writes it to the console, with the
 * temporary ID that the console has now. */
int DwcAuth_SaveWiFiId(DwcWifiInfo *info, void *page) {
    DwcWifiInfo current;
    DWCi_BM_GetWiFiInfo(&current);
    info->userId = info->newUserId;
    info->newUserId = current.newUserId;
    return DWCi_BM_SetWiFiInfo(info, page) != 0;
}
