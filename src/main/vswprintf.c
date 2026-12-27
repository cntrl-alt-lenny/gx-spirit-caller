typedef struct {
    unsigned short *data;
    unsigned int size;
    unsigned int pos;
} Buffer;

extern int __wStringWrite(Buffer *buf, int src, unsigned int count);
extern int __wpformatter(int (*write)(Buffer *, int, unsigned int), Buffer *ctx,
    const unsigned short *fmt, void *args);

int vswprintf(unsigned short *data, unsigned int size, const unsigned short *format, void *args) {
    Buffer buf;
    int result;

    buf.data = data;
    buf.size = size;
    buf.pos = 0;
    result = __wpformatter(__wStringWrite, &buf, format, args);
    if (result < 0) {
        return result;
    }
    if ((unsigned int)result < size) {
        data[result] = 0;
        return result;
    }
    (data + size)[-1] = 0;
    return -1;
}
