/* Dwc_InitConnection: get the connection to the internet ready for Dwc_StartConnection. The state
 * lives in the caller's memory. computePriority is for the thread that does the long sums of the
 * secure connection (guess). */
#include "../game/dwc_session.h"
#include <nitro/mi.h>

extern void Dwc_SelectAuthServer(int server);
extern void Cps_SetComputePriority(int priority);

void Dwc_InitConnection(DwcLink *link, int dmaNumber, int unused, int computePriority) {
    if (gDwcLink != 0) {
        return;
    }
    MI_CpuFill8(link, 0, sizeof(*link));
    link->dmaNumber = dmaNumber;
    link->mode = 1;
    link->state = DWC_LINK_READY;
    link->isWatched = 0;
    gDwcLink = link;
    Dwc_SelectAuthServer(0);
    Cps_SetComputePriority(computePriority);
}
