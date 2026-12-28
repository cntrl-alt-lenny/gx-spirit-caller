#include "../game/dwc_http.h"

extern char gDwcAuthFreeWorkTag[]; /* "FREE DWCauth" */

void DwcAuth_FreeResources(void) {
    if (gDwcAuthWork == 0) {
        return;
    }

    DwcHttpFreeFunc freeFunc = gDwcAuthWork->config.free;

    if (gDwcAuthWork->http != 0) {
        DwcHttp_CleanupRequest(gDwcAuthWork->http);
    }
    freeFunc(gDwcAuthFreeWorkTag, gDwcAuthWork, 0);
    gDwcAuthWork = 0;
}
