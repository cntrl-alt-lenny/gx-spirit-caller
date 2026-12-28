#include <nitro/os_sync.h>
#include <runtime/stdio.h>

extern char gHttpHeaderEnd[];
extern char gHttpLineEnd[];
extern char gDwcHttpContentLengthHeader[];
extern int func_020aaddc(const char *s);
extern char *strstr(char *haystack, char *needle);

typedef struct {
    char *data;
    char *cur;
} Buffer;

typedef struct {
    char pad0[0x1a04];
    Buffer buf;
    char pad1a0c[8];
    char lock[0x18];
    int length;
    int bodyLength;
} Self;

int DwcHttp_ParseHeaderLengths(Self *self) {
    Buffer *buf;
    char *text;
    char *body;
    char *p;
    char *value;
    char *end;
    char saved;

    text = self->buf.data;
    buf = &self->buf;
    if (strstr(text, gHttpHeaderEnd) == 0) {
        return 0;
    }
    body = strstr(text, gHttpHeaderEnd) + 4;
    OS_LockMutex(self->lock);
    self->bodyLength = buf->cur - body;
    OS_UnlockMutex(self->lock);
    p = strstr(buf->data, gDwcHttpContentLengthHeader);
    if (p == 0) {
        return 1;
    }
    value = p + func_020aaddc(gDwcHttpContentLengthHeader);
    end = strstr(value, gHttpLineEnd);
    saved = *end;
    *end = 0;
    OS_LockMutex(self->lock);
    self->length = atol(value);
    OS_UnlockMutex(self->lock);
    *end = saved;
    return 1;
}
