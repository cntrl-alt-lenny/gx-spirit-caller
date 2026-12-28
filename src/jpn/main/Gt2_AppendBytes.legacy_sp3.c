#include <runtime/string.h>

#include "../game/datagrams.h"

extern char gGt2BufferFileName[];
extern char gGt2BufferSpaceAssertText[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

void Gt2_AppendBytes(Gt2Buffer *b, void *src, int n) {
    if (src == 0) {
        return;
    }
    if (n == 0) {
        return;
    }
    if (n == -1) {
        n = Runtime_GetStringLength(src);
    }
    if (b->len + n > b->size) {
        Assert_Fail(gGt2BufferSpaceAssertText, gGt2BufferFileName, 0, 0x40);
    }
    memcpy(b->data + b->len, src, n);
    b->len += n;
}
