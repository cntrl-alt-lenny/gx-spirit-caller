/* Zero the returned buffer if the callback supplies one. */

typedef void *(*fn_02032e38_t)(void *a, int b);

typedef struct {
    char            _pad[0xeb4];
    fn_02032e38_t   fn;          /* +0xeb4 */
} ctx_02032e38_t;

extern void MI_CpuFill8(void *p, int b, void *c);

void *func_02032de4(ctx_02032e38_t *ctx, void *arg1, int arg2) {
    void *r = ctx->fn(arg1, arg2);
    if (r != 0) {
        MI_CpuFill8(r, 0, arg1);
    }
    return r;
}
