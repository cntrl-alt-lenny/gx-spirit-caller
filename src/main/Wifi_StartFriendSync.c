#include "game/wifi_link.h"
#include "game/wifi_session.h"

/* Wifi_OnFriendRemoved  a friend was removed */

int Wifi_StartFriendSync(WifiSession *session) {
    int result = Dwc_StartFriendUpdate(0, Wifi_OnFriendSyncDone, (int)session,
                                       Wifi_OnFriendStatus, (int)session, Wifi_OnFriendRemoved,
                                       (int)session);

    session->flags |= SESSION_UPDATES_FRIENDS;
    return result;
}
