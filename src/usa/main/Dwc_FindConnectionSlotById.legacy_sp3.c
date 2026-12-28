/* Dwc_FindConnectionSlotById: the place in gDwcConnectionSlots with the connection to the player with this profile ID;
 * 0 if the first count players of the match do not have it. */
#include "../game/dwc_session.h"

extern void *Dwc_FindPlayerConnection(int playerId);
extern unsigned char func_020467ec(void *connection);
extern void **func_02046778(int slot);

void *Dwc_FindConnectionSlotById(int profileId, int count) {
    unsigned char i;

    for (i = 0; i < count; i++) {
        if (profileId == gDwcControl->match.peerIds[i]) {
            break;
        }
    }
    if (i >= count) {
        return 0;
    }
    return func_02046778(
        func_020467ec(Dwc_FindPlayerConnection(gDwcControl->match.playerIds[i])));
}
