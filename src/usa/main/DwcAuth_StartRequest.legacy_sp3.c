#include <nitro/mi.h>
#include "../game/dwc_http.h"

extern char gDwcAuthAllocWorkTag[]; /* "ALLOC DWCauth" */
extern int gDwcAuthResult;
extern int gDwcAuthSendIsWfc; /* 1 would add the field "iswfc" */

/* Allocates the login's block, sends the first request and starts the login thread.
 * Returns 0, or a DWC_AUTH_ status; a block that is already there counts as a memory error. */
int DwcAuth_StartRequest(DwcAuthConfig *config, DwcHttp *http) {
    DwcHttpAllocFunc alloc = config->alloc;

    if (gDwcAuthWork != 0) {
        return DWC_AUTH_ERROR_MEMORY;
    }
    gDwcAuthWork = alloc(gDwcAuthAllocWorkTag, sizeof(DwcAuth));
    if (gDwcAuthWork == 0) {
        return DWC_AUTH_ERROR_MEMORY;
    }
    MI_CpuFill8(gDwcAuthWork, 0, sizeof(DwcAuth));
    gDwcAuthWork->http = http;
    gDwcAuthResult = 0;
    MI_CpuFill8(&gDwcAuthWork->result, 0, sizeof(DwcAuthResult));
    gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR;
    gDwcAuthWork->config = *config;
    gDwcAuthWork->config.ingamesn[25] = 0;
    gDwcAuthWork->config.gsbrcd[11] = 0;
    gDwcAuthWork->status = DwcAuth_SendRequest(1);
    if (gDwcAuthWork->status != 0) {
        return gDwcAuthWork->status;
    }
    gDwcAuthSendIsWfc = 0;
    DwcAuth_StartWorker();
    return 0;
}
