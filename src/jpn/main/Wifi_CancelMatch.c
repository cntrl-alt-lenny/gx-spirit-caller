/* Wifi_CancelMatch: thunk to DwcMatch_RequestCancellation, which takes no argument. */

#include "../game/dwc_peers.h"

struct WifiSession;
int Wifi_CancelMatch(struct WifiSession *p) {
    return DwcMatch_RequestCancellation();
}
