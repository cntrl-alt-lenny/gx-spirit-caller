typedef struct {
    unsigned short *data;
    unsigned int size;
    unsigned int pos;
} Buffer;

extern int func_020aec70(Buffer *buf, int src, unsigned int count);
extern int func_020ae380(int (*write)(Buffer *, int, unsigned int), Buffer *buf, const unsigned short *format, void *args);

int func_020aecd8(unsigned short *data, unsigned int size, const unsigned short *format, void *args) {
    Buffer buf;
    int result;
    buf.data = data;
    buf.size = size;
    buf.pos = 0;
    result = func_020ae380(func_020aec70, &buf, format, args);
    if (result < 0)
        return result;
    if ((unsigned int)result < size) {
        data[result] = 0;
        return result;
    }
    (data + size)[-1] = 0;
    return -1;
}

