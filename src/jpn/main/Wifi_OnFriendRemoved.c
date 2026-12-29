#include "../game/wifi_session.h"

extern void Dwc_InspectRecord(DwcUserData *userData, DwcRecord *record);

/* The library's callback for a removed friend (DwcRemovedCallback); `arg` is the session. Hands the
 * record that stays to Dwc_InspectRecord, then tells the game. */
void Wifi_OnFriendRemoved(int removedIndex, int sameAsIndex, int arg) {
    WifiSession *session = (WifiSession *)arg;
    WifiPlayer *player = &session->player;      /* the original adds the two offsets one by one */

    Dwc_InspectRecord(&player->userData, &player->friends[sameAsIndex]);
    if (session->friendRemovedCallback == 0) {
        return;
    }
    session->friendRemovedCallback(removedIndex, sameAsIndex);
}
