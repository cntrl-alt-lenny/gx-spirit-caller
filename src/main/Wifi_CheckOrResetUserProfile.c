#include "game/wifi_session.h"

extern int DWC_CheckUserData(DwcUserData *userData);
extern int DWC_CheckHasProfile(DwcUserData *userData);
struct DwcUserData;
extern void func_02052c38(struct DwcUserData *userData);
extern void Dwc_CreateUserRecord(DwcUserData *userData, int gameCode);

/* Returns 1 if the user data is good and has a profile. Bad user data is made anew, and the friend
 * list is cleared with it. */
int Wifi_CheckOrResetUserProfile(WifiSession *session) {
    WifiPlayer *player = &session->player;

    if (DWC_CheckUserData(&player->userData)) {
        if (DWC_CheckHasProfile(&player->userData)) {
            func_02052c38(&player->userData);
            return 1;
        }
        func_02052c38(&player->userData);
        return 0;
    }
    Dwc_CreateUserRecord(&player->userData, session->gameCode);
    func_02052c38(&player->userData);
    Wifi_ClearFriendList(session);
    return 0;
}
