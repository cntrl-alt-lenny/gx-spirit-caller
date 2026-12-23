extern signed char *func_020a7388(signed char *dst, signed char *src, int n);
struct Buffer { signed char *data; int unk4; int size; int used; };

int func_020577d8(void *ctx, struct Buffer *buf) {
    if (!buf || !buf->data || !buf->used) return 0;
    buf->size -= buf->used;
    if (buf->size != 0) func_020a7388(buf->data, buf->data + buf->used, buf->size);
    buf->data[buf->size] = 0;
    buf->used = 0;
    return 0;
}
