#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

extern void *Wireless_GetLinkWork(void);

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
