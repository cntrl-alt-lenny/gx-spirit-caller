#include "game/dwc_data.h"

/* Sends data that must arrive to one player. */
int DwcData_SendReliable(int playerId, void *data, int size) {
    return DwcData_BeginReliableSend(1, playerId, data, size);
}
