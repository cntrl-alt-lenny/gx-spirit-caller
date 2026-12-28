#include "../game/dwc_http.h"

extern char gDwcNetCheckFreeHttpTag[]; /* "FREE DWChttp" */
extern char gDwcNetCheckFreeBody302Tag[]; /* "FREE DWCnetcheck->body_302" */
extern char gDwcNetCheckFreeBodyWayportLabel[]; /* "FREE DWCnetcheck->body_wayport" */
extern char gDwcNetCheckFreeWorkTag[]; /* "FREE DWCnetcheck" */

void DwcNetCheck_FreeResources(void) {
    DwcHttpFreeFunc freeFunc = gDwcNetCheckWork->config.free;

    if (gDwcNetCheckHttp != 0) {
        DwcHttp_CleanupRequest(gDwcNetCheckHttp);
        freeFunc(gDwcNetCheckFreeHttpTag, gDwcNetCheckHttp, 0);
        gDwcNetCheckHttp = 0;
    }
    DwcAuth_FreeResources();
    if (gDwcNetCheckWork == 0) {
        return;
    }
    if (gDwcNetCheckWork->body302 != 0) {
        freeFunc(gDwcNetCheckFreeBody302Tag, gDwcNetCheckWork->body302, 0);
        gDwcNetCheckWork->body302 = 0;
    }
    if (gDwcNetCheckWork->bodyWayport != 0) {
        freeFunc(gDwcNetCheckFreeBodyWayportLabel, gDwcNetCheckWork->bodyWayport, 0);
        gDwcNetCheckWork->bodyWayport = 0;
    }
    freeFunc(gDwcNetCheckFreeWorkTag, gDwcNetCheckWork, 0);
    gDwcNetCheckWork = 0;
}
