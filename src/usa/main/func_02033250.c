#include <nitro/mi.h>

#include "../game/wifi_session.h"

/* Copies the name up to its end or DWC_PLAYER_NAME_SIZE - 1 characters. */
void Wifi_SetPlayerName(WifiSession *session, const unsigned short *name) {
    WifiPlayer *player = &session->player;
    int i;

    MI_CpuFill8(player->playerName, 0, sizeof(player->playerName));
    for (i = 0; i < DWC_PLAYER_NAME_SIZE; i++) {
        if (name[i] == 0) {
            player->playerName[i] = 0;
            break;
        }
        player->playerName[i] = name[i];
    }
    player->playerName[DWC_PLAYER_NAME_SIZE - 1] = 0;
}
