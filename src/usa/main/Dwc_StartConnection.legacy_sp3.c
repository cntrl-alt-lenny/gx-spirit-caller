/* Dwc_StartConnection: start connecting to the internet, after Dwc_InitConnection. */
#include "../game/dwc_session.h"
#include <nitro/mi.h>

enum { DETAIL_NOT_SET_UP = -4, DETAIL_NOT_STARTED = -6 };

extern int DwcAp_InitConnection(DwcLinkSettings *settings);

void Dwc_StartConnection(void) {
    DwcLinkSettings settings;

    /* The jump keeps this error at the end of the function, as in the original. */
    if (gDwcLink == 0) {
        goto notSetUp;
    }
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

notSetUp:
    Dwc_SetError(DWC_ERROR_FATAL, DETAIL_NOT_SET_UP);
}
