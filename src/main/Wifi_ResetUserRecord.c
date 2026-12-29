#include "game/dwc_account.h"
#include "game/wifi_session.h"

struct DwcUserData;

/* Makes the user data anew and clears the buddy flags of the friends, whose records stay. */
void Wifi_ResetUserRecord(WifiSession *session) {
    WifiPlayer *player = &session->player;

    Dwc_CreateUserRecord(&player->userData, session->gameCode);
    Dwc_InspectLoginIds(&player->userData);
    Wifi_ClearBuddyFlags(session);
}
