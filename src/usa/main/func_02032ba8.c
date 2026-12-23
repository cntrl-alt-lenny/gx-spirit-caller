/* func_02032ba8: stack-arg dispatcher via r1 — `(arg1)->fn_ee8()` if non-null.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr r1, [r1, #0xee8]
 *     cmp r1, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     blx r1
 *     ldmia sp!, {r3, pc}
 *
 * Sibling of func_020329ac — different fn-ptr offset, different
 * caller-arg position used to index.
 */

typedef void (*fn4_self_t)(int a, void *self, int c, int d);

typedef struct {
    char        _pad[0xee8];
    fn4_self_t  fn_ee8;
} ctx_ee8_t;

void func_02032ba8(int a, ctx_ee8_t *ctx, int c, int d) {
    fn4_self_t f = ctx->fn_ee8;
    if (f != 0) f(a, (void *)f, c, d);
}
