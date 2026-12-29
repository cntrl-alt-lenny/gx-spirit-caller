#include "../game/nat_data.h"
#include "../game/nat_session.h"

struct DArray;

void GsNat_FreeNegotiations(void) {
    if (gGsNatNegotiations == 0) {
        return;
    }
    DArray_FreeArray(gGsNatNegotiations);
    gGsNatNegotiations = 0;
}
