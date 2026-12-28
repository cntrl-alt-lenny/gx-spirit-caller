#include "../game/dwc_match.h"

extern unsigned char Dwc_GetConnectionPlayerId(void *connection);

/* The answer to a ping: tells the game the latency (the round trip, in ms) and whose it is. */
void DwcData_CallPingCallback(void *connection, int latency) {
    void (*callback)(int, int) = gDwcDataWork->pingCallback;

    if (callback == 0) {
        return;
    }
    int playerId = Dwc_GetConnectionPlayerId(connection);
    callback = gDwcDataWork->pingCallback;
    callback(latency, playerId);
}
