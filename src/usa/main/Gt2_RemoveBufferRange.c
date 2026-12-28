#include <runtime/string.h>

typedef struct {
    char *data;
    int   _4;
    int   len;
} buf_0206133c_t;

extern char gGt2BufferStartAssertText[];
extern char gGt2BufferFileName[];
extern char gGt2ShortenAssertText[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

void Gt2_RemoveBufferRange(buf_0206133c_t *b, int off, int n) {
    signed char *p;

    if (off == -1) {
        off = b->len - n;
    }
    if (off > b->len) {
        Assert_Fail(gGt2BufferStartAssertText, gGt2BufferFileName, 0, 0x4f);
    }
    if (n > b->len - off) {
        Assert_Fail(gGt2ShortenAssertText, gGt2BufferFileName, 0, 0x50);
    }
    p = (signed char *)b->data + off;
    memmove(p, p + n, b->len - off - n);
    b->len -= n;
}
