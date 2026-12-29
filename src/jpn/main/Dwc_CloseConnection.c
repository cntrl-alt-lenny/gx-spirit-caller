/* Dwc_CloseConnection: close the connection to the internet and wait until it is closed. */
#include "../game/dwc_ap.h"
#include "../game/dwc_connections.h"
#include "../game/thread_ops.h"
#include "../game/dwc_session.h"

enum { WAIT_MILLISECONDS = 10 };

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
