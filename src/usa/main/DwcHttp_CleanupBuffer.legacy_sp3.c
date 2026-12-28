#include <nitro/mi.h>
#include "../game/dwc_http.h"

extern char gDwcHttp_FreeBufferTag[]; /* "FREE buf->buffer" */

/* Frees the buffer's block and clears the buffer. */
void DwcHttp_CleanupBuffer(DwcHttp *http, DwcHttpBuffer *buf) {
    char *block = buf->buffer;
    DwcHttpFreeFunc freeFunc = http->params.free;

    if (block != 0) {
        freeFunc(gDwcHttp_FreeBufferTag, block, 0);
    }
    MI_CpuFill8(buf, 0, sizeof(*buf));
}
