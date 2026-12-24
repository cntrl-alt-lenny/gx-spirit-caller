#include <runtime/string.h>

typedef struct {
    char *data;
    int   _4;
    int   len;
} buf_0206133c_t;

extern char data_02101350[];
extern char data_02101368[];
extern char data_02101374[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

void func_020612c8(buf_0206133c_t *b, int off, int n) {
    signed char *p;

    if (off == -1) {
        off = b->len - n;
    }
    if (off > b->len) {
        Assert_Fail(data_02101350, data_02101368, 0, 0x4f);
    }
    if (n > b->len - off) {
        Assert_Fail(data_02101374, data_02101368, 0, 0x50);
    }
    p = (signed char *)b->data + off;
    memmove(p, p + n, b->len - off - n);
    b->len -= n;
}
