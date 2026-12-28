#include <nitro/os_time.h>

#include "../game/dwc_match.h"

extern int Dwc_IsPlayerConnected(int playerId);
extern int Dwc_GetPlayerList(unsigned char **playerIds);
extern int Dwc_GetLocalPlayerId(void);
extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);

void DwcData_UpdateTransfers(void) {
    unsigned char *playerIds;
    int count;
    int i;
    int playerId;
    DwcDataPlayer *player;
    unsigned long long now;
    int size;

    if (gDwcDataWork == 0) {
        return;
    }
    count = Dwc_GetPlayerList(&playerIds);
    for (i = 0; i < count; i++) {
        playerId = playerIds[i];
        if (Dwc_IsPlayerConnected(playerId)) {
            player = DwcData_GetPlayerSlot(playerId);
            if (gDwcDataWork->timeoutCallback && player->timeout) {
                now = OS_GetTick();
                if ((unsigned int)_ll_udiv((now - player->receiveTick) << 6, 33514) > player->timeout) {
                    gDwcDataWork->timeoutCallback(playerId);
                    player->receiveTick = now;
                }
            }
        }
        if (playerId != Dwc_GetLocalPlayerId() && DwcData_GetSendState(playerId) == 1) {
            player = DwcData_GetPlayerSlot(playerId);
            size = gDwcDataWork->sendChunk;
            if (player->sendLength - player->sentLength <= size) {
                size = player->sendLength - player->sentLength;
            }
            if (DwcData_GetSendSpace(playerId) >= size) {
                DwcData_SendToPlayer(playerId, (void *)(player->sendData + player->sentLength), size, 1);
                player->sentLength += size;
                int sendLength = player->sendLength;
                if (player->sentLength == sendLength) {
                    player->sendState = 0;
                    player->sendData = 0;
                    player->sentLength = 0;
                    player->sendLength = 0;
                    if (gDwcDataWork->sendCallback) {
                        gDwcDataWork->sendCallback(sendLength, playerId);
                    }
                }
            }
        }
    }
}

