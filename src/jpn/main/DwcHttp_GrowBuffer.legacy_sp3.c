#include "../game/dwc_http.h"

extern char gDwcHttpAllocNewBufferTag[];                                     /* "ALLOC newptr" */
extern char gDwcHttp_FreeBufferTag[];                                     /* "FREE buf->buffer" */
extern void MI_CpuCopyBytes(const void *src, void *dst, int size); /* copies bytes */

/* Moves the buffer into a block that is extra bytes larger. Returns 0 on failure. */
int DwcHttp_GrowBuffer(DwcHttp *http, DwcHttpBuffer *buf, int extra) {
    DwcHttpFreeFunc freeFunc = http->params.free;
    DwcHttpAllocFunc allocFunc = http->params.alloc;
    char *block;

    if (extra <= 0) {
        return 0;
    }
    block = allocFunc(gDwcHttpAllocNewBufferTag, buf->size + extra);
    if (block == 0) {
        return 0;
    }
    MI_CpuCopyBytes(buf->buffer, block, buf->size);
    freeFunc(gDwcHttp_FreeBufferTag, buf->buffer, 0);
    if (block == 0) {
        return 0;
    }
    buf->cur = buf->cur + (block - buf->buffer);
    buf->size = buf->size + extra;
    buf->buffer = block;
    buf->end = block + buf->size;
    return 1;
}
