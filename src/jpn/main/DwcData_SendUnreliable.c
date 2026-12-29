#include "../game/dwc_data.h"
#include "../game/dwc_status.h"
#include "../game/dwc_match.h"

extern int Dwc_IsPlayerConnected(int playerId);

/* Sends a message to a player unreliably, if it fits in one piece. Returns 1 if the send was asked
 * for; whether it went out is not checked. */
int DwcData_SendUnreliable(int playerId, void *data, int size) {
    unsigned short limit;
    void (*callback)(int, int);

    if (Dwc_HasError() != 0) {
        return 0;
    }
    if (Dwc_IsPlayerConnected(playerId) == 0) {
        return 0;
    }
    limit = gDwcDataWork->sendChunk;
    if (size > limit) {
        return 0;
    }
    DwcData_SendToPlayer(playerId, data, size, 0);
    callback = gDwcDataWork->sendCallback;
    if (callback != 0) {
        callback(size, playerId);
    }
    return 1;
}
