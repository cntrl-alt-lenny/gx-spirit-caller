#include "game/wifi_link.h"
#include <nitro/mi.h>

#include "game/wifi_session.h"

/* Returns -1 if there is a list already or no memory for one, else 0. */
int Wifi_AllocateFriendList(WifiSession *session, int count) {
    WifiPlayer *player = &session->player;
    int size;

    if (player->friends != 0) {
        return -1;
    }
    size = count * sizeof(DwcRecord);
    player->friends = Wifi_AllocateClearedBlock(session, size, 4);
    if (player->friends == 0) {
        return -1;
    }
    MI_CpuFill8(player->friends, 0, size);
    return 0;
}
