typedef void *(*fn_02032e38_t)(void *a, int b);
typedef struct { char _pad[0xeb4]; fn_02032e38_t fn; } ctx_02032e38_t;
typedef struct { char pad[0x80]; void *entries; } Inner;
typedef struct { char pad[0xdf4]; Inner inner; } Context;

extern void *func_02032de4(ctx_02032e38_t *ctx, int size, int align);
extern void MI_CpuFill8(void *dst, int val, unsigned int size);

int func_02032680(Context *ctx, int count) {
    Inner *inner = &ctx->inner;
    int size;

    if (inner->entries != 0) return -1;
    size = count * 12;
    inner->entries = func_02032de4((ctx_02032e38_t *)ctx, size, 4);
    if (inner->entries == 0) return -1;
    MI_CpuFill8(inner->entries, 0, size);
    return 0;
}
