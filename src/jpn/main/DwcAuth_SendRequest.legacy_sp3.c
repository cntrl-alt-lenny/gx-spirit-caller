#include <nitro/os_sync.h>
#include <runtime/string_compare.h>
#include "../game/dwc_http.h"

extern char gDwcAuthReleaseUrl[]; /* "https://nas.nintendowifi.net/ac" */
extern OSThreadInfo gOsThreadInfo;
extern int DwcAuth_BuildRequestFields(DwcHttp *http, const char *gsbrcd, const u16 *ingamesn);

/* Builds the login request and starts its thread. Returns 0, or DWC_AUTH_ERROR_REQUEST. */
int DwcAuth_SendRequest(int readWifiInfo) {
    if (strcmp((u8 *)gDwcAuth_HttpParams.url, (u8 *)gDwcAuthReleaseUrl) != 0) {
        gDwcAuth_HttpParams.otherServer = 1;
    }
    gDwcAuth_HttpParams.alloc = gDwcAuthWork->config.alloc;
    gDwcAuth_HttpParams.free = gDwcAuthWork->config.free;
    if (DwcHttp_InitRequest(gDwcAuthWork->http, &gDwcAuth_HttpParams) != 0) {
        return DWC_AUTH_ERROR_REQUEST;
    }
    if (readWifiInfo == 1) {
        DWCi_BM_GetWiFiInfo(&gDwcAuthWifiInfo);
    }
    gDwcAuthWork->status = DwcAuth_BuildRequestFields(
        gDwcAuthWork->http, gDwcAuthWork->config.gsbrcd, gDwcAuthWork->config.ingamesn);
    if (gDwcAuthWork->status != 0) {
        return DWC_AUTH_ERROR_REQUEST;
    }
    if (DwcHttp_FinishHeaders(gDwcAuthWork->http) != 0) {
        return DWC_AUTH_ERROR_REQUEST;
    }
    DwcHttp_StartRequestThread(gDwcAuthWork->http,
                               OS_GetThreadPriority(gOsThreadInfo.current) - 1);
    return 0;
}
