#include "../game/wifi_session.h"

extern void Dwc_ClearUserDataDirtyFlag(DwcUserData *userData);

void Wifi_MarkUserRecordSaved(WifiSession *session) {
    Dwc_ClearUserDataDirtyFlag(&session->player.userData);
}
