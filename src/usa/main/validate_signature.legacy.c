#include <runtime/string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    u8 pad[0x468];
    u8 bytes[0x14];
    int len;
    u8 pad2[0x124];
    u8 *p;
    int n;
} Ctx;

typedef struct {
    int unused;
    int n;
    u8 *p;
    int n2;
    u8 *p2;
} Input;

extern void *(*gCpsAlloc)(int);
extern void (*gCpsFree)(void *);
extern void CPSi_big_from_char(u16 *out, u8 *in, int length, int capacity);
extern void CPSi_big_power(u16 *out, u16 *base, u16 *exp, int, u16 *mod);
extern void CPSi_char_from_big(u8 *dst, u16 *src, int, int capacity);
extern int enter_computebound(void);
extern void exit_computebound(int id);

int validate_signature(Ctx *ctx, Input *in) {
    int i, id, count, byte;
    u16 *b, *c, *buf;
    u8 *a;

    if (!ctx->p || !ctx->n || !in->p2 || !in->n2 || !in->p || !in->n) {
        return 2;
    }
    count = (in->n << 1) / 2;
    buf = gCpsAlloc(count * 8);
    if (!buf) {
        return 2;
    }
    a = (u8 *)(buf + count);
    b = (u16 *)a + count;
    c = b + count;
    CPSi_big_from_char((u16 *)a, ctx->p, ctx->n, count);
    CPSi_big_from_char(b, in->p2, in->n2, count);
    CPSi_big_from_char(c, in->p, in->n, count);
    id = enter_computebound();
    CPSi_big_power(buf, (u16 *)a, b, count, c);
    exit_computebound(id);
    CPSi_char_from_big(a, buf, in->n, count);
    byte = ((u8 *)buf)[count * 2];
    count = 0;
    if (byte != 0 || (a)[1] != 1) {
        count = 2;
    } else {
        i = 2;
        while (i < in->n) {
            if ((a)[i] != 0xff) {
                break;
            }
            i++;
        }
        if (i + 1 >= in->n || (a)[i] != 0 || (a)[i + 1] != 0x30 || memcmp(ctx->bytes, a + in->n -
            ctx->len, ctx->len)) {
            count = 2;
        }
    }
    gCpsFree(buf);
    return count;
}
