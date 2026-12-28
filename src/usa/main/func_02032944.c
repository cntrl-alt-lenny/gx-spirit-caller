#include "../game/wifi_session.h"

extern void func_02052be4(DwcUserData *userData, DwcRecord *record);

/* The library's callback for a removed friend (DwcRemovedCallback); `arg` is the session. Hands the
 * record that stays to func_02052be4, then tells the game. */
void func_02032944(int removedIndex, int sameAsIndex, int arg) {
    WifiSession *session = (WifiSession *)arg;
    WifiPlayer *player = &session->player;      /* the original adds the two offsets one by one */

    func_02052be4(&player->userData, &player->friends[sameAsIndex]);
    if (session->friendRemovedCallback == 0) {
        return;
    }
    session->friendRemovedCallback(removedIndex, sameAsIndex);
}
