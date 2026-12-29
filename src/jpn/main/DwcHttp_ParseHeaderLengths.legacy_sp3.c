#include <runtime/string_compare.h>
#include "../game/network_text.h"

#include <nitro/os_sync.h>
#include <runtime/stdio.h>

extern char gDwcHttpContentLengthHeader[];
extern int Runtime_GetStringLength(const char *s);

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
    if (strstr((unsigned char *)text, (const unsigned char *)gHttpHeaderEnd) == 0) {
        return 0;
    }
    body = (char *)strstr((unsigned char *)text, (const unsigned char *)gHttpHeaderEnd) + 4;
    OS_LockMutex(&self->lengthMutex);
    self->bodyLength = buf->cur - body;
    OS_UnlockMutex(&self->lengthMutex);
    p = (char *)strstr((unsigned char *)buf->buffer,
            (const unsigned char *)gDwcHttpContentLengthHeader);
    if (p == 0) {
        return 1;
    }
    value = p + Runtime_GetStringLength(gDwcHttpContentLengthHeader);
    end = (char *)strstr((unsigned char *)value, (const unsigned char *)gHttpLineEnd);
    saved = *end;
    *end = 0;
    OS_LockMutex(&self->lengthMutex);
    self->contentLength = atol(value);
    OS_UnlockMutex(&self->lengthMutex);
    *end = saved;
    return 1;
}
