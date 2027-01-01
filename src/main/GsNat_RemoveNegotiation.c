/* Takes a negotiation out of the list of those that run. `key` is its address. */

#include "game/nat_data.h"
#include "game/buddy_profiles.h"
#include "game/nat_session.h"

struct DArray;

void GsNat_RemoveNegotiation(void *key) {
    int i = 0;

    if (DArray_GetCount(gGsNatNegotiations) <= 0) {
        return;
    }
    do {
        if (key == DArray_GetItem(gGsNatNegotiations, i)) {
            DArray_RemoveSlot(gGsNatNegotiations, i);
            return;
        }
        i++;
    } while (i < DArray_GetCount(gGsNatNegotiations));
}
