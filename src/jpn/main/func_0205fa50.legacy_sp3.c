#include <runtime/string.h>

typedef struct {
    int x0;
    int x4;
    int x8;
    int xc;
    int x10;
    int x14;
    char *buf;
    int cap;
    int x20;
    int x24;
    char _pad28[0x114];
    int x13c;
    int x140;
} Stream;

extern void *GsMem_Alloc(int size);
extern void Gpi_SetErrorString(void *context, char *message);
extern char data_02100d40[];

int func_0205fa50(void *pp, Stream **out, int id) {
    Stream *s = (Stream *)GsMem_Alloc(0x144);

    if (s == 0) {
        Gpi_SetErrorString(pp, data_02100d40);
        return 1;
    }
    memset(s, 0, 0x144);
    s->x0 = id;
    s->x4 = -1;
    s->x8 = 0;
    s->x10 = 0;
    s->x14 = 0;
    s->xc = 0;
    s->x20 = 0;
    s->x24 = 0;
    s->cap = 0x1000;
    s->buf = (char *)GsMem_Alloc(s->cap + 1);
    if (s->buf != 0) {
        s->x13c = 0;
        s->x140 = 0;
        *out = s;
        return 0;
    }
    Gpi_SetErrorString(pp, data_02100d40);
    return 1;
}
