typedef struct {
    char *data;
    int   cap;
    int   len;
} buf_020613d8_t;

extern char data_02101368[];
extern char data_02101398[];
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void *func_020a7274(void *dst, signed char *src, int count);
extern int func_020aace8(char *s);

void func_02061364(buf_020613d8_t *b, signed char *src, int n) {
    if (src == 0) {
        return;
    }
    if (n == 0) {
        return;
    }
    if (n == -1) {
        n = func_020aace8((char *)src);
    }
    if (b->len + n > b->cap) {
        func_020a6c60(data_02101398, data_02101368, 0, 0x40);
    }
    func_020a7274(b->data + b->len, src, n);
    b->len += n;
}
