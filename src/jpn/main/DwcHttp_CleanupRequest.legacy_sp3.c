#include <nitro/mi.h>
#include "../game/dwc_http.h"

extern char gDwcHttp_FreeLowRecvBufTag[]; /* "FREE http->lowrecvbuf" */
extern char gDwcHttpFreeLowSendBufTag[]; /* "FREE http->lowsendbuf" */
extern void DwcHttp_CleanupBuffer(DwcHttp *http, DwcHttpBuffer *buf);

/* Frees everything the request allocated and clears the block, which stays the caller's. */
void DwcHttp_CleanupRequest(DwcHttp *http) {
    DwcHttpFreeFunc freeFunc = http->params.free;

    if (http == 0) {
        return;
    }
    DwcHttp_FreeResponseFields(http, http->entry, DWC_HTTP_FIELD_COUNT);
    DwcHttp_CleanupBuffer(http, &http->reply);
    DwcHttp_CleanupBuffer(http, &http->request);
    if (http->lowRecvBuf != 0) {
        freeFunc(gDwcHttp_FreeLowRecvBufTag, http->lowRecvBuf, 0);
        http->lowRecvBuf = 0;
    }
    if (http->lowSendBuf != 0) {
        freeFunc(gDwcHttpFreeLowSendBufTag, http->lowSendBuf, 0);
        http->lowSendBuf = 0;
    }
    MI_CpuFill8(http, 0, sizeof(*http));
}
