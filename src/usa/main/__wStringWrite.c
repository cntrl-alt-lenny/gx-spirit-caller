extern int wmemcpy(int a, int b, int c);

typedef struct {
    unsigned short *data;
    unsigned int size;
    unsigned int pos;
} Buffer;

int __wStringWrite(Buffer *buf, int src, unsigned int count) {
    int result;

    if (buf->pos + count > buf->size) {
        count = buf->size - buf->pos;
    }
    result = wmemcpy((int)(buf->data + buf->pos), src, count);
    buf->pos += count;
    return result;
}
