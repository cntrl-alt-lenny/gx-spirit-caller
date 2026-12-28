#include "../game/dwc_session.h"

struct DwcConsoleId;
extern int DWCi_AUTH_GetNewWiFiInfo(struct DwcConsoleId *rec);
struct DwcBackupPage;
extern int DWCi_BM_SetWiFiInfo(struct DwcConsoleId *info, struct DwcBackupPage *page);

int DWCi_AUTH_MakeWiFiID(void *arg) {
    DwcConsoleId ids;
    if (DWCi_AUTH_GetNewWiFiInfo(&ids) == 0) {
        return 0;
    }
    return DWCi_BM_SetWiFiInfo(&ids, arg) != 0;
}
