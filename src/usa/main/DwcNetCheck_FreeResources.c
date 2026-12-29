#include "../game/dwc_net_check_data.h"
#include "../game/dwc_http.h"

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
