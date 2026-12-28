/* Dwc_CloseConnection: close the connection to the internet and wait until it is closed. */
#include "../game/dwc_session.h"

enum { WAIT_MILLISECONDS = 10 };

extern int DwcAp_StepShutdown(void);
extern void OS_Sleep(unsigned int delay);

void Dwc_CloseConnection(void) {
    if (gDwcLink == 0) {
        return;
    }
    if (gDwcLink->state == DWC_LINK_READY) {
        gDwcLink = 0;
        return;
    }
    while (DwcAp_StepShutdown() == 0) {
        OS_Sleep(WAIT_MILLISECONDS);
    }
    gDwcLink = 0;
}
