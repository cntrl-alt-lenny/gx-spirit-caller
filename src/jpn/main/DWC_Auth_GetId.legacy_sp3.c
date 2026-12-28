#include "../game/dwc_session.h"

#include "../game/console_ids.h"

extern void DWCi_BM_GetWiFiInfo(DwcConsoleId *id);

void DWC_Auth_GetId(ConsoleIds *out) {
    DwcConsoleId id;
    DWCi_BM_GetWiFiInfo(&id);
    out->userId = id.userId;
    out->newUserId = id.newUserId;
    if (id.userId == 0) {
        out->isValid = 0;
    } else {
        out->isValid = 1;
    }
}
