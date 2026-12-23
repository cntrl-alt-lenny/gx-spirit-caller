/* func_02032bd8: stack-arg dispatcher via r0 — `(arg0)->fn_ef4()` if non-null.
 * Sibling of func_02032ba8 with the ctx pointer in r0.
 */

typedef void (*fn4_self_t)(void *self, int b, int c, int d);

typedef struct {
    char        _pad[0xef4];
    fn4_self_t  fn_ef4;
} ctx_ef4_t;

void func_02032bd8(ctx_ef4_t *ctx, int b, int c, int d) {
    fn4_self_t f = ctx->fn_ef4;
    if (f != 0) f((void *)f, b, c, d);
}
