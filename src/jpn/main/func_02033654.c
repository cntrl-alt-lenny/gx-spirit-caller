#include "../game/wifi_session.h"

extern int Dwc_IsUserDataDirty(DwcUserData *userData);

int Wifi_IsUserRecordDirty(WifiSession *session) {
    return Dwc_IsUserDataDirty(&session->player.userData);
}
