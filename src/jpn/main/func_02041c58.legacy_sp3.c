#include <nitro/os_sync.h>
#include <runtime/stdio.h>

extern char data_020fe710[];
extern char data_020fe72c[];
extern char data_020fe8c8[];
extern int func_020aace8(const char *s);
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

int func_02041c58(Self *self) {
    Buffer *buf;
    char *text;
    char *body;
    char *p;
    char *value;
    char *end;
    char saved;

    text = self->buf.data;
    buf = &self->buf;
    if (strstr(text, data_020fe710) == 0) {
        return 0;
    }
    body = strstr(text, data_020fe710) + 4;
    OS_LockMutex(self->lock);
    self->bodyLength = buf->cur - body;
    OS_UnlockMutex(self->lock);
    p = strstr(buf->data, data_020fe8c8);
    if (p == 0) {
        return 1;
    }
    value = p + func_020aace8(data_020fe8c8);
    end = strstr(value, data_020fe72c);
    saved = *end;
    *end = 0;
    OS_LockMutex(self->lock);
    self->length = atol(value);
    OS_UnlockMutex(self->lock);
    *end = saved;
    return 1;
}
