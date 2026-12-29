/* Dwc_StartConnection: start connecting to the internet, after Dwc_InitConnection. */
#include "../game/dwc_ap.h"
#include "../game/dwc_connections.h"
#include "../game/dwc_session.h"
#include <nitro/mi.h>

enum { DETAIL_NOT_SET_UP = -4, DETAIL_NOT_STARTED = -6 };

void Dwc_StartConnection(void) {
    DwcLinkSettings settings;

    if (gDwcLink != 0) {
        if (gDwcLink->state != DWC_LINK_READY) {
            return;
        }

        MI_CpuFill8(&settings, 0, sizeof(settings));
        settings.dmaNumber = gDwcLink->dmaNumber;
        settings.mode = gDwcLink->mode;
        settings.alloc = Dwc_AllocateMemory;
        settings.free = Dwc_FreeMemory;
        gDwcLink->state = DWC_LINK_CONNECTING;

        if (DwcAp_InitConnection(&settings) != 0) {
            return;
        }
        Dwc_SetError(DWC_ERROR_FATAL, DETAIL_NOT_STARTED);
        return;
    }
    Dwc_SetError(DWC_ERROR_FATAL, DETAIL_NOT_SET_UP);
}
