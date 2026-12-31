#include "../game/dwc_connections.h"
#include "../game/wifi_session.h"

struct WifiSession;

int Wifi_CaptureConnectionError(struct WifiSession *session) {
    int kind = Dwc_UpdateConnectionStatus();

    switch (kind) {
    case DWC_LINK_CONNECTED:
        break;
    case DWC_LINK_FAILED:
    case DWC_LINK_BROKEN:
        if (Wifi_CaptureError(session) != 0) {
            return -1;
        }
        break;
    }
    return 0;
}
