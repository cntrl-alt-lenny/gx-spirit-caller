/* func_02032724: free the list that func_020326d4 allocated, if there is one, through the
 * context's own release function. */

typedef struct { char pad[0x80]; void *entries; } Inner;
typedef struct { char pad[0xdfc]; Inner inner; } Context;

extern int func_02032e6c(void *ctx, int arg);

void func_02032724(Context *ctx) {
    Inner *inner = &ctx->inner;

    if (inner->entries == 0) return;
    func_02032e6c(ctx, (int)inner->entries);
    inner->entries = 0;
}
