#include "../game/dwc_http.h"

extern int DWCi_BM_SetWiFiInfo(DwcWifiInfo *info, void *page);

/* Makes the temporary user ID of `info` the user ID and writes it to the console, with the
 * temporary ID that the console has now. */
int DwcAuth_SaveWiFiId(DwcWifiInfo *info, void *page) {
    DwcWifiInfo current;
    DWCi_BM_GetWiFiInfo(&current);
    info->userId = info->tempUserId;
    info->tempUserId = current.tempUserId;
    return DWCi_BM_SetWiFiInfo(info, page) != 0;
}
