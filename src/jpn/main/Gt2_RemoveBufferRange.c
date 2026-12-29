#include "../game/gt2_data.h"
#include "../game/datagrams.h"
#include "../game/buddy_service.h"
#include <runtime/string.h>

void Gt2_RemoveBufferRange(Gt2Buffer *b, int off, int n) {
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
