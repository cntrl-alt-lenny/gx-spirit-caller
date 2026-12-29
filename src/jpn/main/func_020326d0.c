#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

void Wifi_FreeFriendList(WifiSession *session) {
    WifiPlayer *player = &session->player;

    if (player->friends == 0) {
        return;
    }
    Wifi_FreeBlock(session, player->friends);
    player->friends = 0;
}
