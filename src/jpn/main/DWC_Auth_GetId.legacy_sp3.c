#include "../game/dwc_session.h"

typedef struct {
    unsigned long long a;
    unsigned long long b;
    int valid;
} Ids;

extern void DWCi_BM_GetWiFiInfo(DwcConsoleId *id);

void DWC_Auth_GetId(Ids *out) {
    DwcConsoleId id;
    DWCi_BM_GetWiFiInfo(&id);
    out->a = id.userId;
    out->b = id.newUserId;
    if (id.userId == 0) {
        out->valid = 0;
    } else {
        out->valid = 1;
    }
}
