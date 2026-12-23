#include <runtime/string.h>

struct Buffer { signed char *data; int unk4; int size; int used; };

int func_02057764(void *ctx, struct Buffer *buf) {
    if (!buf || !buf->data || !buf->used) return 0;
    buf->size -= buf->used;
    if (buf->size != 0) memmove(buf->data, buf->data + buf->used, buf->size);
    buf->data[buf->size] = 0;
    buf->used = 0;
    return 0;
}
