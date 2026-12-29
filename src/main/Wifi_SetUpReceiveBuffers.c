#include "game/wifi_session.h"

extern int Dwc_GetPlayerList(unsigned char **playerIds);
extern int Dwc_GetLocalPlayerId(void);
extern int DwcData_SetReceiveBuffer(int playerId, unsigned char *buffer, int size);
extern int DwcData_SetPlayerTimeout(int playerId, int timeout);

/* Gives each other player in the match a part of playerBuffers, and the time-out. */
void Wifi_SetUpReceiveBuffers(WifiSession *session) {
    unsigned char *playerIds;
    int i;
    int skipped;
    int count;

    count = Dwc_GetPlayerList(&playerIds);
    skipped = 0;
    for (i = 0; i < count; i++) {
        int playerId = playerIds[i];

        if (playerId == Dwc_GetLocalPlayerId()) {
            skipped++;
        } else {
            int size = session->playerBufferSize;
            char *buffer = session->playerBuffers;
            int index = i - skipped;

            buffer += index * size;
            DwcData_SetReceiveBuffer(playerId, (unsigned char *)buffer, size);
            DwcData_SetPlayerTimeout(playerIds[i], session->timeout);
        }
    }
}
