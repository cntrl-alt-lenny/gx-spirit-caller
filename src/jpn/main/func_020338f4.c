#include "../game/wifi_session.h"

extern int Dwc_GetLocalPlayerId(void);
extern int DwcData_CanSendMessageType1(int playerId);         /* can a message to the player be sent? */
extern int Dwc_IsPlayerConnected(int playerId);
/* Sends to the other players of the mask; returns the mask without those that failed. */
extern unsigned int DwcData_ProcessRemotePlayerMask(unsigned int mask, void *data, int size);

/* Sends the data to the other players of the mask once all of them can take it. Returns the mask
 * without those it did not go to, or 0 while a connected one is still busy. This player's own bit
 * is not cleared. */
int Wifi_TrySendReliable(WifiSession *session, unsigned int mask, void *data, int size) {
    int i;

    for (i = 0; i < session->maxPlayers; i++) {
        if (i == Dwc_GetLocalPlayerId()) {
            continue;
        }
        if (!(mask & (1 << i))) {
            continue;
        }
        if (DwcData_CanSendMessageType1((unsigned char)i) != 0) {
            continue;
        }
        if (Dwc_IsPlayerConnected(i & 0xff) == 0) {
            mask &= ~(1 << i);
            continue;
        }
        return 0;
    }
    return DwcData_ProcessRemotePlayerMask(mask, data, size);
}
