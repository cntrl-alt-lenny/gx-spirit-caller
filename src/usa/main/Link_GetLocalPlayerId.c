#include "../game/wifi_session.h"

extern int Link_ReadKind(void);
extern void *Wireless_GetLinkWork(void);
extern int Dwc_GetLocalPlayerId(void);

int Link_GetLocalPlayerId(void) {
    switch (Link_ReadKind()) {
    case 1:
        return Link_ReadStoredPlayerId(Wireless_GetLinkWork());
    case 2:
        return Dwc_GetLocalPlayerId();
    default:
        return 0;
    }
}
