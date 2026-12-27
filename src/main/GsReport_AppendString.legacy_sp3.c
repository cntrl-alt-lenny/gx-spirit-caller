#include <runtime/string.h>

typedef struct {
    char data[0x800];
    int  len;
} sbuf_02067294_t;

extern int func_020aaddc(const char *s);

void GsReport_AppendString(sbuf_02067294_t *b, char *s) {
    int n = func_020aaddc(s) + 1;

    if (n > 0x800 - b->len) {
        n = 0x800 - b->len;
    }
    if (n == 0) {
        return;
    }
    memcpy(b->data + b->len, (signed char *)s, n);
    b->len += n;
    b->data[b->len - 1] = 0;
}
