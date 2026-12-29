/* Dwc_ClearError: zero-store sibling of Dwc_SetError. If the gate global != 9,
 * clear the (dac0,dac4) pair. Legacy mwcc 1.2/sp2p3 predicates the body
 * (movne/strne); the 2.0 build branches (early bxeq) -> near-miss. */
#include "../game/dwc_status.h"

extern int gDwcErrorKind;
extern int gDwcErrorCode;

void Dwc_ClearError(void) {
    if (gDwcErrorKind != 9) {
        gDwcErrorKind = 0;
        gDwcErrorCode = 0;
    }
}
