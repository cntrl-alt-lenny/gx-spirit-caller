#include "../game/dwc_account.h"
#include "../game/wifi_session.h"

void Wifi_MarkUserRecordSaved(WifiSession *session) {
    Dwc_ClearUserDataDirtyFlag(&session->player.userData);
}
