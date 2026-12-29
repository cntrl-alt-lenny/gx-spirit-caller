/* Wifi_StepDisconnect: thunk to Dwc_StepDisconnect, which takes no argument. */

#include "../game/dwc_session.h"

struct WifiSession;
int Wifi_StepDisconnect(struct WifiSession *p) {
    return Dwc_StepDisconnect();
}
