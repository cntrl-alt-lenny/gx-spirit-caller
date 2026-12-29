#include "../game/wifi_session.h"

extern int Dwc_StartFriendUpdate(int unused, DwcUpdateCallback callback, int arg,
                                 DwcStatusCallback statusCallback, int statusArg,
                                 DwcRemovedCallback removedCallback, int removedArg);
extern void Wifi_OnFriendSyncDone(int error, int isChanged, int arg);
extern void Wifi_OnFriendStatus(int friendIndex, int status, char *location, int arg);
extern void Wifi_OnFriendRemoved(int removedIndex, int sameAsIndex, int arg);  /* a friend was removed */

int Wifi_StartFriendSync(WifiSession *session) {
    int result = Dwc_StartFriendUpdate(0, Wifi_OnFriendSyncDone, (int)session,
                                       Wifi_OnFriendStatus, (int)session, Wifi_OnFriendRemoved,
                                       (int)session);

    session->flags |= SESSION_UPDATES_FRIENDS;
    return result;
}
