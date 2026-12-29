/* Sends to every player in `mask` but this one. Returns the mask without those the send failed
 * for. */
#include "../game/dwc_data.h"
#include "../game/dwc_status.h"

unsigned int DwcData_SendUnreliableToMask(unsigned int mask, void *data, int size) {
    unsigned char playerId;
    unsigned int bit;

    for (playerId = 0; playerId < 32; playerId++) {
        bit = (playerId != 0) ? (1 << playerId) : 1;
        if ((mask & bit) && playerId != Dwc_GetLocalPlayerId()) {
            if (DwcData_SendUnreliable(playerId, data, size) == 0) {
                mask &= ~bit;
            }
        }
    }
    return mask;
}
