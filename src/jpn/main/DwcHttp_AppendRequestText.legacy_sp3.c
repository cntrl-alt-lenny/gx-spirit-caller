#include "../game/dwc_http.h"

extern char gDwcHttpTextFormat[];
extern int Runtime_GetStringLength(const char *s);
extern int OS_SNPrintf(signed char *dst, unsigned int size, const signed char *format, ...);

int DwcHttp_AppendRequestText(DwcHttp *http, const char *s) {
    int len;
    int room;
    int n;
    DwcHttpBuffer *buf;
    buf = &http->request;
    len = Runtime_GetStringLength(s);
    room = buf->end - buf->cur;
    if (len > room) {
        if (DwcHttp_GrowBuffer(http, buf, len - room + 1) == 0) {
            return 1;
        }
        room = buf->end - buf->cur;
    }
    n = OS_SNPrintf((signed char *)buf->cur, room, (const signed char *)gDwcHttpTextFormat, s);
    if (n != len) {
        return 1;
    }
    buf->cur += n;
    return 0;
}
