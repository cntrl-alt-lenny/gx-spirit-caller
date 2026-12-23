typedef struct {
    char data[0x800];
    int  len;
} sbuf_02067294_t;

extern void *func_020a7274(void *dst, signed char *src, int count);
extern int func_020aace8(const char *s);

void func_02067220(sbuf_02067294_t *b, char *s) {
    int n = func_020aace8(s) + 1;

    if (n > 0x800 - b->len) {
        n = 0x800 - b->len;
    }
    if (n == 0) {
        return;
    }
    func_020a7274(b->data + b->len, (signed char *)s, n);
    b->len += n;
    b->data[b->len - 1] = 0;
}
