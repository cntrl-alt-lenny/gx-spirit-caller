/* func_020326d0: free the list that func_02032680 allocated, if there is one, through the
 * context's own release function. */

typedef struct { char pad[0x80]; void *entries; } Inner;
typedef struct { char pad[0xdf4]; Inner inner; } Context;

extern int func_02032e18(void *ctx, int arg);

void func_020326d0(Context *ctx) {
    Inner *inner = &ctx->inner;

    if (inner->entries == 0) return;
    func_02032e18(ctx, (int)inner->entries);
    inner->entries = 0;
}
