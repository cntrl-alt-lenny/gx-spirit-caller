#include "game/wifi_session.h"

extern void Dwc_CreateUserRecord(DwcUserData *userData, int gameCode);
struct DwcUserData;
extern void Dwc_InspectLoginIds(struct DwcUserData *userData);

/* Makes the user data anew and clears the buddy flags of the friends, whose records stay. */
void Wifi_ResetUserRecord(WifiSession *session) {
    WifiPlayer *player = &session->player;

    Dwc_CreateUserRecord(&player->userData, session->gameCode);
    Dwc_InspectLoginIds(&player->userData);
    Wifi_ClearBuddyFlags(session);
}
