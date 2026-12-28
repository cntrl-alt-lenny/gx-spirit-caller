#include <nitro/os_sync.h>
#include <runtime/stdio.h>

extern char gHttpHeaderEnd[];
extern char gHttpLineEnd[];
extern char gDwcHttpContentLengthHeader[];
extern int Runtime_GetStringLength(const char *s);
extern char *strstr(char *haystack, char *needle);

#include "../game/dwc_http.h"

int DwcHttp_ParseHeaderLengths(DwcHttp *self) {
    DwcHttpBuffer *buf;
    char *text;
    char *body;
    char *p;
    char *value;
    char *end;
    char saved;

    text = self->reply.buffer;
    buf = &self->reply;
    if (strstr(text, gHttpHeaderEnd) == 0) {
        return 0;
    }
    body = strstr(text, gHttpHeaderEnd) + 4;
    OS_LockMutex(&self->lengthMutex);
    self->bodyLength = buf->cur - body;
    OS_UnlockMutex(&self->lengthMutex);
    p = strstr(buf->buffer, gDwcHttpContentLengthHeader);
    if (p == 0) {
        return 1;
    }
    value = p + Runtime_GetStringLength(gDwcHttpContentLengthHeader);
    end = strstr(value, gHttpLineEnd);
    saved = *end;
    *end = 0;
    OS_LockMutex(&self->lengthMutex);
    self->contentLength = atol(value);
    OS_UnlockMutex(&self->lengthMutex);
    *end = saved;
    return 1;
}
