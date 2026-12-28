#include <nitro/mi.h>
#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

/* The error code before the thread has set one. */
#define DWC_NETCHECK_NO_CODE -99999

extern int gDwcNetCheck_IsRedirected;    /* 1 after a 302: the login request then carries the SSID */
extern char gDwcNetCheckAllocTag[]; /* "ALLOC DWCnetcheck" */
extern char gDwcNetCheckAllocHttpTag[]; /* "ALLOC DWChttp" */

/* Allocates the check and its request and starts the thread. Returns 0, or
 * DWC_NETCHECK_ERROR_MEMORY, also when one is already there. */
int DwcNetCheck_StartCheck(DwcNetCheckConfig *config) {
    DwcHttpAllocFunc alloc = config->alloc;

    if (gDwcNetCheckWork != 0) {
        return DWC_NETCHECK_ERROR_MEMORY;
    }
    gDwcNetCheckWork = alloc(gDwcNetCheckAllocTag, sizeof(DwcNetCheck));
    if (gDwcNetCheckWork == 0) {
        return DWC_NETCHECK_ERROR_MEMORY;
    }
    MI_CpuFill8(gDwcNetCheckWork, 0, sizeof(DwcNetCheck));
    gDwcNetCheckWork->errorCode = DWC_NETCHECK_NO_CODE;
    gDwcNetCheckWork->config = *config;
    if (gDwcNetCheckHttp != 0) {
        return DWC_NETCHECK_ERROR_MEMORY;
    }
    gDwcNetCheckHttp = alloc(gDwcNetCheckAllocHttpTag, sizeof(DwcHttp));
    if (gDwcNetCheckHttp == 0) {
        return DWC_NETCHECK_ERROR_MEMORY;
    }
    gDwcNetCheck_IsRedirected = 0;
    OS_InitMutex(&gDwcNetCheckWork->mutex);
    DwcNetCheck_StartWorker();
    return 0;
}
