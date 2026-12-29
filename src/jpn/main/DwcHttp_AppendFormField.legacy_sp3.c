#include "../game/buddy_service.h"
#include <nitro/os_format.h>
#include "../game/dwc_http.h"

/* Runtime_GetStringLength  the length of a text */

extern char gDwcHttpFirstFieldFormat[];             /* "%s=" */
extern char gDwcHttpNextFieldFormat[];             /* "&%s=" */
extern int Dwc_EncodeBase64Variant(const void *src, unsigned int size, char *dst,
        unsigned int capacity);

/* Appends "name=" and src in the variant of Base64 to the request. Returns 0, or 1 on failure. */
int DwcHttp_AppendFormField(DwcHttp *http, const char *name, const void *src, unsigned int size) {
    int encodedSize;
    DwcHttpBuffer *buf;
    const char *format;
    int needed;
    int room;
    int n;

    buf = &http->request;
    format = http->formFieldCount == 0 ? gDwcHttpFirstFieldFormat : gDwcHttpNextFieldFormat;
    ++http->formFieldCount;
    encodedSize = Dwc_EncodeBase64Variant(src, size, 0, 0);
    needed = Runtime_GetStringLength(format) - 2 + Runtime_GetStringLength(name) + encodedSize;
    room = buf->end - buf->cur;
    if (needed > room) {
        if (DwcHttp_GrowBuffer(http, buf, needed - room + 1) == 0) {
            return 1;
        }
        room = buf->end - buf->cur;
    }
    n = OS_SNPrintf(buf->cur, room, format, name);
    buf->cur += n;
    if (Dwc_EncodeBase64Variant(src, size, buf->cur, buf->end - buf->cur - 1) < 0) {
        return 1;
    }
    buf->cur += encodedSize;
    *buf->cur = 0;
    return 0;
}
