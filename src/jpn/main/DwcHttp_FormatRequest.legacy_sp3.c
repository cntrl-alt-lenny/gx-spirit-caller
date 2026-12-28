#include <nitro/os_format.h>
#include "../game/dwc_http.h"

extern char gDwcHttpPostRequestFormat[];             /* the lines of a POST: the path, then the host */
extern char gDwcHttpGetRequestFormat[];             /* the lines of a GET: the path, then the host */
extern int Runtime_GetStringLength(const char *s); /* the length of a text */

/* Allocates the request and writes its first lines. Returns 0, or 1 on failure. */
int DwcHttp_FormatRequest(DwcHttp *http) {
    const char *format;
    DwcHttpBuffer *buf;
    int len;
    int n;

    buf = &http->request;
    format = http->params.method == DWC_HTTP_POST ? gDwcHttpPostRequestFormat : gDwcHttpGetRequestFormat;
    len = Runtime_GetStringLength(http->host);
    len += Runtime_GetStringLength(format) - 4 + Runtime_GetStringLength(http->path);
    if (DwcHttp_AllocateBuffer(http, &http->request, len + 0x400) != 1) {
        return 1;
    }
    n = OS_SNPrintf(buf->cur, buf->size, format, http->path, http->host);
    buf->cur += n;
    return 0;
}
