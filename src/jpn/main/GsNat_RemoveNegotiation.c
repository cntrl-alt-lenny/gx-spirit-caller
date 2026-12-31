/* GsNat_RemoveNegotiation: linear search; for i in [0,count) compare key against
 * DArray_GetItem(g,i); on match tail-call DArray_RemoveSlot(g,i). count via
 * DArray_GetCount(g); guard count<=0.
 *
 *   n=DArray_GetCount(*g); if(n<=0) return;
 *   for(i=0;;){ if(key==DArray_GetItem(*g,i)) { DArray_RemoveSlot(*g,i); return; }
 *              if(++i>=DArray_GetCount(*g)) return; }
 */

#include "../game/nat_data.h"
#include "../game/buddy_profiles.h"
#include "../game/nat_session.h"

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
