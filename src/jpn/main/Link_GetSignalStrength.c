/* Link_GetSignalStrength — mode dispatch to two calls */

#include "../game/dwc_connections.h"
#include "../game/wifi_link.h"
#include "../game/wm_operations.h"

int Link_GetSignalStrength(void) {
    switch (Link_ReadKind()) {
    case 1:
        return WM_GetLinkLevel();
    case 2:
        return Dwc_GetLinkLevel();
    }
    return 0;
}
