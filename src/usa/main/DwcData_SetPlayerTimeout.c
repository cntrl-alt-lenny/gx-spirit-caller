#include "../game/dwc_data.h"
#include <nitro/os_time.h>

#include "../game/dwc_match.h"

/* After each `timeout` ms without data from the player the timeout callback runs (0: never). */
int DwcData_SetPlayerTimeout(int playerId, int timeout) {
    DwcDataWork *data = gDwcDataWork;
    DwcDataPlayer *player;
    unsigned long long tick;

    if (data == 0) {
        return 0;
    }
    player = &data->players[playerId];
    player->timeout = timeout;
    tick = OS_GetTick();
    player = &gDwcDataWork->players[playerId];
    player->receiveTick = tick;
    return 1;
}
