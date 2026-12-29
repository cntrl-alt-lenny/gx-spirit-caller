#include "../game/nat_session.h"

struct DArray;
extern struct DArray *gGsNatNegotiations;

void GsNat_FreeNegotiations(void) {
    if (gGsNatNegotiations == 0) {
        return;
    }
    DArray_FreeArray(gGsNatNegotiations);
    gGsNatNegotiations = 0;
}
