#include "../game/dwc_http.h"

extern char gDwcHttpAllocBufferTag[]; /* "ALLOC buf->buffer" */

/* Gives buf a block of size bytes and sets it to the start. Returns 0 on failure. */
int DwcHttp_AllocateBuffer(DwcHttp *http, DwcHttpBuffer *buf, int size) {
    DwcHttpAllocFunc allocFunc = http->params.alloc;

    if (size == 0) {
        return 0;
    }
    buf->buffer = allocFunc(gDwcHttpAllocBufferTag, size);
    if (buf->buffer == 0) {
        return 0;
    }
    buf->cur = buf->buffer;
    buf->size = size;
    buf->end = buf->buffer + buf->size;
    return 1;
}
