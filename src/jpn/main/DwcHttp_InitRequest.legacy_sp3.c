#include <nitro/mi.h>
#include "../game/dwc_http.h"

extern char gDwcHttpAllocLowRecvBufTag[]; /* "ALLOC http->lowrecvbuf" */
extern char gDwcHttpAllocLowSendBufTag[]; /* "ALLOC http->lowsendbuf" */
extern int DwcHttp_ParseUrl(DwcHttp *http, const char *url);

/* Clears the block, takes a copy of params, allocates the buffers and writes the first lines of the
 * request. Returns http->result: DWC_HTTP_OK or DWC_HTTP_ERROR_INIT. */
int DwcHttp_InitRequest(DwcHttp *http, DwcHttpParams *params) {
    DwcHttpAllocFunc alloc = params->alloc;

    MI_CpuFill8(http, 0, sizeof(*http));
    http->contentLength = -1;
    http->bodyLength = -1;
    http->params = *params;
    http->lowRecvBuf = alloc(gDwcHttpAllocLowRecvBufTag, DWC_HTTP_RECV_SOCKET_SIZE);
    if (http->lowRecvBuf == 0) {
        http->result = DWC_HTTP_ERROR_INIT;
        return 1;
    }
    http->lowSendBuf = alloc(gDwcHttpAllocLowSendBufTag, DWC_HTTP_SEND_SOCKET_SIZE);
    if (http->lowSendBuf == 0) {
        http->result = DWC_HTTP_ERROR_INIT;
        return 1;
    }
    if (DwcHttp_AllocateBuffer(http, &http->reply, http->params.recvSize) == 0) {
        http->result = DWC_HTTP_ERROR_INIT;
        return 1;
    }
    if (DwcHttp_ParseUrl(http, params->url) == 0) {
        http->result = DWC_HTTP_ERROR_INIT;
        return 1;
    }
    http->result = DwcHttp_FormatRequest(http);
    if (http->result == DWC_HTTP_OK) {
        http->ready = 0xff;
    }
    return http->result;
}
