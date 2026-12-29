#include "../game/nat_data.h"
#include "../game/nat_session.h"

struct DArray;
struct GsNatNegotiation;

void GsNat_UpdateNegotiations(void) {
    int i;

    if (gGsNatNegotiations == 0) {
        return;
    }
    for (i = DArray_GetCount(gGsNatNegotiations) - 1; i >= 0; i--) {
        GsNat_UpdateNegotiation(DArray_GetItem(gGsNatNegotiations, i));
    }
}
