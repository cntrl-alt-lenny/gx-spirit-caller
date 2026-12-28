#include "game/wifi_session.h"

extern void Dwc_CreateUserRecord(DwcUserData *userData, int gameCode);
struct DwcUserData;
extern void func_02052c38(struct DwcUserData *userData);

/* Makes the user data anew and clears the buddy flags of the friends, whose records stay. */
void Wifi_ResetUserRecord(WifiSession *session) {
    WifiPlayer *player = &session->player;

    Dwc_CreateUserRecord(&player->userData, session->gameCode);
    func_02052c38(&player->userData);
    Wifi_ClearBuddyFlags(session);
}
