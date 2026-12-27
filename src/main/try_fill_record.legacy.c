typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    u8 pad0[0x455];
    u8 state;
    u8 retained;
    u8 pad1[0x3cd];
    u8 *buffer;
    u32 total;
    u32 used;
} Context;
struct S0980 {
    u8 pad0[8];
    u8 f_8;
    u8 pad1[3];
    Context *ctx;
    u8 pad2[0x2c];
    int f_3c;
    int f_40;
    int f_44;
};
extern void CPSi_SocConsumeRaw(int size, struct S0980 *connection);
extern int CPSi_TcpReadRaw(int *out, void *connection);
extern void parse_record_in_buf(Context *ctx, u8 *packet);
extern void func_02094688(const void *src, void *dst, int n);
extern void *(*gCpsAlloc)(int);

void try_fill_record(struct S0980 *s) {
    Context *ctx = s->ctx;
    int count;
    u8 *p;
    int complete;

    if (ctx->buffer == 0) {
        if ((u32)s->f_44 < 5) {
            return;
        }
        p = (u8 *)CPSi_TcpReadRaw(&count, s);
        count = (p[3] << 8) + p[4] + 5;
        if ((u32)count > 0x4805) {
            ctx->state = 9;
            return;
        }
        ctx->buffer = gCpsAlloc(count);
        if (ctx->buffer == 0) {
            ctx->state = 9;
            return;
        }
        ctx->total = count;
        ctx->used = 0;
        ctx->retained = 0;
    } else {
        if (s->f_44 == 0) {
            return;
        }
    }
    p = (u8 *)CPSi_TcpReadRaw(&count, s);
    if ((u32)count >= ctx->total - ctx->used) {
        count = ctx->total - ctx->used;
        complete = 1;
    } else {
        complete = 0;
    }
    func_02094688(p, ctx->buffer + ctx->used, count);
    CPSi_SocConsumeRaw(count, s);
    if (complete) {
        parse_record_in_buf(ctx, ctx->buffer);
        if (ctx->retained == 0) {
            ctx->buffer = 0;
        }
    } else {
        ctx->used = ctx->used + count;
    }
}
