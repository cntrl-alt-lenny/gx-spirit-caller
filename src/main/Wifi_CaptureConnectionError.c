#include "game/dwc_connections.h"
#include "game/wifi_session.h"

struct WifiSession;

int Wifi_CaptureConnectionError(struct WifiSession *session) {
    int kind = Dwc_UpdateConnectionStatus();

    switch (kind) {
    case 4:
        break;
    case 7:
    case 8:
        if (Wifi_CaptureError(session) != 0) {
            return -1;
        }
        break;
    }
    return 0;
}
