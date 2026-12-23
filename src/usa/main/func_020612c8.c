typedef struct {
    char *data;
    int   _4;
    int   len;
} buf_0206133c_t;

extern char data_02101350[];
extern char data_02101368[];
extern char data_02101374[];
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern signed char *func_020a7294(signed char *dst, signed char *src, int n);

void func_020612c8(buf_0206133c_t *b, int off, int n) {
    signed char *p;

    if (off == -1) {
        off = b->len - n;
    }
    if (off > b->len) {
        func_020a6c60(data_02101350, data_02101368, 0, 0x4f);
    }
    if (n > b->len - off) {
        func_020a6c60(data_02101374, data_02101368, 0, 0x50);
    }
    p = (signed char *)b->data + off;
    func_020a7294(p, p + n, b->len - off - n);
    b->len -= n;
}
