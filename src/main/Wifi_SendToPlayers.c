#include "game/wifi_session.h"

extern int Dwc_GetLocalPlayerId(void);
extern int Dwc_IsPlayerConnected(int playerId);
extern unsigned int DwcData_SendUnreliableToMask(unsigned int mask, void *data, int size);

/* Sends to the players in `mask` that are connected; the data may get lost on the way. */
void Wifi_SendToPlayers(WifiSession *session, unsigned int mask, void *data, int size) {
    unsigned int i;

    for (i = 0; i < session->maxPlayers; i++) {
        if (i != Dwc_GetLocalPlayerId() && (mask & (1 << i))) {
            if (Dwc_IsPlayerConnected((unsigned char)i) == 0) {
                mask &= ~(1 << i);
            }
        }
    }
    DwcData_SendUnreliableToMask(mask, data, size);
}
