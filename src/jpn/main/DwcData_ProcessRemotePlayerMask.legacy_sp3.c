/* Sends the data to the other players of the mask. Returns the mask without those it could not be
 * sent to; a bit of this player stays set. */
#include "../game/dwc_data.h"
#include "../game/dwc_status.h"

unsigned int DwcData_ProcessRemotePlayerMask(unsigned int mask, void *data, int size) {
    unsigned char i;
    unsigned int bit;

    for (i = 0; i < 32; i++) {
        bit = (i != 0) ? (1 << i) : 1;
        if ((mask & bit) && i != Dwc_GetLocalPlayerId()) {
            if (DwcData_SendReliable(i, data, size) == 0) {
                mask &= ~bit;
            }
        }
    }
    return mask;
}
