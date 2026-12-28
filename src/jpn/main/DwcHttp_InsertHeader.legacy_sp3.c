#include <nitro/os_format.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>
#include "../game/dwc_http.h"

extern char gDwcHttpHeaderLineFormat[];             /* "%s: %s\r\n" */
extern char gHttpHeaderEnd[];             /* "\r\n\r\n" */
extern int func_020aace8(const char *s); /* the length of a text */

/* Puts the line "name: value" before the empty line that ends the request's headers.
 * Returns 0, or 1 on failure. */
int DwcHttp_InsertHeader(DwcHttp *http, const char *name, const char *value) {
    int len;
    DwcHttpBuffer *buf;
    int formatLen;
    int room;
    char saved;
    char *p;
    int n;

    buf = &http->request;
    len = func_020aace8(value);
    formatLen = func_020aace8(gDwcHttpHeaderLineFormat);
    len += formatLen - 4 + func_020aace8(name);
    room = buf->end - buf->cur;
    if (len + 1 > room) {
        if (DwcHttp_GrowBuffer(http, buf, len - room + 1) == 0) {
            return 1;
        }
    }
    p = (char *)strstr((u8 *)buf->buffer, (const u8 *)gHttpHeaderEnd) + 2;
    /* The new line's terminator overwrites the first byte moved up, so that byte is put back. */
    saved = *p;
    memmove(p + len, p, func_020aace8(p) + 1);
    n = OS_SNPrintf(p, len + 1, gDwcHttpHeaderLineFormat, name, value);
    p[n] = saved;
    buf->cur += len;
    return 0;
}
