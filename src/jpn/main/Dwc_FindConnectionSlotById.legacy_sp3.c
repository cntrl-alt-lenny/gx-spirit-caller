/* Dwc_FindConnectionSlotById: the place in gDwcConnectionSlots with the connection to the player with this profile ID;
 * 0 if the first count players of the match do not have it. */
#include "../game/dwc_session.h"

extern struct Gt2Connection *Dwc_FindPlayerConnection(int playerId);
extern unsigned char Dwc_GetConnectionSlotIndex(void *connection);
extern struct Gt2Connection **Dwc_GetConnectionSlot(int slot);

struct Gt2Connection **Dwc_FindConnectionSlotById(int profileId, int count) {
    unsigned char i;

    for (i = 0; i < count; i++) {
        if (profileId == gDwcControl->match.peerIds[i]) {
            break;
        }
    }
    if (i >= count) {
        return 0;
    }
    return Dwc_GetConnectionSlot(
        Dwc_GetConnectionSlotIndex(Dwc_FindPlayerConnection(gDwcControl->match.playerIds[i])));
}
