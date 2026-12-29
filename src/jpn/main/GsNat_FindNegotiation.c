#include "../game/nat_data.h"
#include "../game/datagrams.h"
#include "../game/buddy_service.h"

struct DArray;

GsNatNegotiation *GsNat_FindNegotiation(int key) {
    GsNatNegotiation *e;
    int i;

    if (gGsNatNegotiations == 0) {
        return 0;
    }
    for (i = 0; i < DArray_GetCount(gGsNatNegotiations); i++) {
        e = DArray_GetItem(gGsNatNegotiations, i);
        if (e->cookie == key) {
            return e;
        }
    }
    return 0;
}
