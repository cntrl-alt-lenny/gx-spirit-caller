#include "game/wifi_session.h"

extern void func_02052c58(DwcUserData *userData, DwcRecord *record);

/* The library's callback for a removed friend (DwcRemovedCallback); `arg` is the session. Hands the
 * record that stays to func_02052c58, then tells the game. */
void Wifi_OnFriendRemoved(int removedIndex, int sameAsIndex, int arg) {
    WifiSession *session = (WifiSession *)arg;
    WifiPlayer *player = &session->player;      /* the original adds the two offsets one by one */

    func_02052c58(&player->userData, &player->friends[sameAsIndex]);
    if (session->friendRemovedCallback == 0) {
        return;
    }
    session->friendRemovedCallback(removedIndex, sameAsIndex);
}
