#include "../game/wifi_session.h"

/* The player's friend code, both halves. */
unsigned long long Wifi_GetFriendCode(WifiSession *session) {
    return *(unsigned long long *)&session->player.friendCodeLow;
}
