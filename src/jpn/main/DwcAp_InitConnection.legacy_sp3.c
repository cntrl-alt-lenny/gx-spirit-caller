#include "../game/dwc_ap.h"
#include "../game/dwc_backup.h"
#include "../game/wireless_scan.h"
#include <nitro/mi.h>
#include "../game/dwc_ap_blocks.h"
#include "../game/library_objects.h"

/* Allocate the five work blocks and release them if the wireless manager fails to initialise. */
int DwcAp_InitConnection(DwcLinkSettings *settings) {
    DwcApContext *context;
    DwcApWork *work;
    DwcNetCheckConfig *checkConfig;
    int result;

    gDwcApContext = (DwcApContext *)settings->alloc(1, sizeof(DwcApContext));
    Fill32(0, gDwcApContext, sizeof(DwcApContext));
    context = gDwcApContext;
    context->alloc = settings->alloc;
    context->free = settings->free;
    context->currentState = 1;
    context->highestState = 1;
    context->allocated = 1;

    gDwcApSearch = DwcAp_AllocateWorkBlock(0x10, sizeof(DwcApWork));
    gDwcAp_WorkBlock2 = DwcAp_AllocateWorkBlock(2, WCM_WORK_MIN_SIZE);
    gDwcApSocketSettings = DwcAp_AllocateWorkBlock(4, sizeof(DwcApSocketSettings));
    gDwcApCallbacks = DwcAp_AllocateWorkBlock(8, sizeof(DwcNetCheckConfig));
    Fill32(0, gDwcApSearch, sizeof(DwcApWork));
    Fill32(0, gDwcAp_WorkBlock2, WCM_WORK_MIN_SIZE);
    Fill32(0, gDwcApSocketSettings, sizeof(DwcApSocketSettings));
    Fill32(0, gDwcApCallbacks, sizeof(DwcNetCheckConfig));

    work = gDwcApSearch;
    work->dmaNumber = settings->dmaNumber;
    work->mode = settings->mode;
    checkConfig = gDwcApCallbacks;
    checkConfig->alloc = (DwcHttpAllocFunc)settings->alloc;
    checkConfig->free = (DwcHttpFreeFunc)settings->free;
    checkConfig->unk8 = 0;
    work->networkFilter = settings->networkFilter;
    work->skipNetworkCheck = settings->skipNetworkCheck;
    DWCi_BM_GetApInfo(work);

    result = WCM_Init(gDwcAp_WorkBlock2, WCM_WORK_MIN_SIZE);
    if (result == WCM_RESULT_FAILED || result >= 4) {
        DwcAp_FreeWorkBlocks();
        return 0;
    }
    return 1;
}
