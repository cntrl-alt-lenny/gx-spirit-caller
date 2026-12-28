#include <nitro/mi.h>

#include "../game/wifi_session.h"

/* Empties all friend records. Always returns 0. */
int Wifi_ClearFriendList(WifiSession *session) {
    MI_CpuFill8(session->player.friends, 0, session->friendCount * sizeof(DwcRecord));
    return 0;
}
