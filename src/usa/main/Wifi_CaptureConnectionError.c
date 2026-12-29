#include "../game/dwc_connections.h"
#include "../game/wifi_session.h"

struct WifiSession;

int Wifi_CaptureConnectionError(struct WifiSession *session) {
    int kind = Dwc_UpdateConnectionStatus();

    if (kind == 4) {
        goto noError;
    }
    if (kind != 7 && kind != 8) {
        goto noError;
    }
    if (Wifi_CaptureError(session) != 0) {
        return -1;
    }
noError:
    return 0;
}
