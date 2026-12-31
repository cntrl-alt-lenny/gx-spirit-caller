#include "../game/dwc_session.h"

int DwcFriends_SetCallbackAndContext(DwcBuddyCallback callback, struct WifiSession *session) {
    if (gDwcFriends == 0) {
        return 0;
    }
    gDwcFriends->buddyCallback = callback;
    gDwcFriends->buddyArg = session;
    return 1;
}
