typedef void *(*alloc_t)(int size, int align);
typedef void (*finish_t)(void *p);
typedef struct { char _pad[0xeb4]; alloc_t fn; } ctx_02032e38_t;
typedef struct {
    char pad[0xea4];
    int count;
    int timeout;
    char pad2[8];
    alloc_t alloc;
    finish_t finish;
} context_t;
extern int data_020fe388;
extern void func_020325d0(void *p);
extern void func_02032628(void *p);
extern int func_02032648(int a, int b, int c);
extern int func_02032668(int a, int b);
extern int func_02032680(ctx_02032e38_t *obj, int count);
/* This caller supplies a third argument, unused by the two-argument callee. */
extern int func_02033000(alloc_t alloc, finish_t finish, ...);
extern void func_020454a0(int a, int b);
extern void MI_CpuFill8(void *dst, int val, unsigned int size);

int func_02033090(context_t *ctx, int count, alloc_t alloc, finish_t finish) {
    int result;
    if (ctx == 0) {
        ctx = alloc(0xf9c, 4);
        if (ctx == 0) return -1;
        MI_CpuFill8(ctx, 0, 0xf9c);
        ctx->alloc = alloc;
        if (count > 0x40) count = 0x40;
        ctx->finish = finish;
        ctx->timeout = 0x7530;
        ctx->count = count;
        if (func_02032680((ctx_02032e38_t *)ctx, count) < 0) return -1;
        func_02032628(ctx);
    }
    func_020325d0((void *)2);
    result = data_020fe388;
    if (result < 0) result = func_02033000(alloc, finish, 0);
    func_020454a0((int)func_02032648, (int)func_02032668);
    return result;
}
