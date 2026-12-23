/* func_020329ac: stack-arg dispatcher — `((arg4)->fn_ed4)()` if non-null.
 * Variant of func_020329c4 with offset 0xed4 instead of 0xed8,
 * and indexes through r3 (4th caller arg) rather than via stack.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr r3, [r3, #0xed4]
 *     cmp r3, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     blx r3
 *     ldmia sp!, {r3, pc}
 *
 * 4-arg signature: r0..r2 pass through to the called fnptr; r3 is
 * dereferenced to load the function pointer at offset 0xed4.
 */

typedef int (*fn3_t)(int, int, int);

typedef struct {
    char  _pad[0xed4];
    fn3_t fn_ed4;
} ctx_ed4_t;

void func_020329ac(int a, int b, int c, ctx_ed4_t *ctx) {
    fn3_t f = ctx->fn_ed4;
    if (f != 0) f(a, b, c);
}
