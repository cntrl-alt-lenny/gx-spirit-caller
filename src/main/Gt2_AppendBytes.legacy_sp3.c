#include <runtime/string.h>

typedef struct {
    char *data;
    int   cap;
    int   len;
} buf_020613d8_t;

extern char data_02101448[];
extern char data_02101478[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_020aaddc(char *s);

void Gt2_AppendBytes(buf_020613d8_t *b, signed char *src, int n) {
    if (src == 0) {
        return;
    }
    if (n == 0) {
        return;
    }
    if (n == -1) {
        n = func_020aaddc((char *)src);
    }
    if (b->len + n > b->cap) {
        Assert_Fail(data_02101478, data_02101448, 0, 0x40);
    }
    memcpy(b->data + b->len, src, n);
    b->len += n;
}
