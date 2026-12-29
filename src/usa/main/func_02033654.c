#include "../game/dwc_account.h"
#include "../game/wifi_session.h"

int Wifi_IsUserRecordDirty(WifiSession *session) {
    return Dwc_IsUserDataDirty(&session->player.userData);
}
