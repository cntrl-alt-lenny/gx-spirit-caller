/* func_02032bc0: stack-arg dispatcher via r2 — `(arg2)->fn_eec()` if non-null.
 * Sibling of func_02032ba8 with the ctx pointer in r2.
 */

typedef void (*fn4_self_t)(int a, int b, void *self, int d);

typedef struct {
    char        _pad[0xeec];
    fn4_self_t  fn_eec;
} ctx_eec_t;

void func_02032bc0(int a, int b, ctx_eec_t *ctx, int d) {
    fn4_self_t f = ctx->fn_eec;
    if (f != 0) f(a, b, (void *)f, d);
}
