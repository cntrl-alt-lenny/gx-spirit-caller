#include "game/dwc_friends.h"
#include "game/dwc_session.h"

/* Wifi_HandleLoginResult installs both callbacks together. */
int DwcFriends_SetCallbackPair(void (*unk54)(int, int, void *, int),
    void (*unk58)(int, int, int, int, void *)) {
    if (!gDwcFriends) {
        return 0;
    }
    gDwcFriends->unk54 = unk54;
    gDwcFriends->unk58 = unk58;
    return 1;
}
