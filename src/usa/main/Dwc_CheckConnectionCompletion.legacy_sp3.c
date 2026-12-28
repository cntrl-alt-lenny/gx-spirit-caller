/* Dwc_CheckConnectionCompletion: 1 if connecting to the internet has come to an end, good or bad;
 * Dwc_UpdateConnectionStatus then finds out which. */
#include "../game/dwc_session.h"

extern int Dwc_UpdateConnectionStatus(void);

int Dwc_CheckConnectionCompletion(void) {
    if (gDwcLink == 0) {
        return 0;
    }
    if (gDwcLink->stepResult == 0) {
        return 0;
    }
    gDwcLink->state = DWC_LINK_CHECKING;
    Dwc_UpdateConnectionStatus();
    return 1;
}
