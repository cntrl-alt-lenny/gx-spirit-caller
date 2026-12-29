#include "../game/wifi_link.h"

extern int Wireless_IsParent(void);

int Link_IsHost(void) {
    switch (Link_ReadKind()) {
    case 1:
        return Wireless_IsParent();
    case 2:
        return Dwc_GetLocalPlayerId() == 0;
    }
    return 0;
}
