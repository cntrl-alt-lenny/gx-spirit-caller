/* func_02004f58: family 6 — 6-arg wrapper + fn-ptr stack arg.
 *
 *     stmfd sp!, {lr}; sub sp, sp, #0xc
 *     ldr ip, [sp, #0x10]   ; arg4 (stack incoming)
 *     ldr lr, [sp, #0x14]   ; arg5 (stack incoming)
 *     str ip, [sp, #0]; ldr ip, [pool]; str lr, [sp, #4]; str ip, [sp, #8]
 *     bl func_02004ef4(a, b, c, d, e, f, &func_02003ac0)
 *     add sp, sp, #0xc; ldmfd sp!, {pc}
 *
 * Sibling family: 3 main picks with same 6-arg wrapper shape.
 */
typedef void (*DrawGlyph)(int *, int, int, int, int, int);
extern void func_02003ac0(int *, int, int, int, int, int);
extern void func_02004ef4(void *, int, int, int, int, int, DrawGlyph);

void func_02004f58(void *a, char *b, int c, int d, int e, int f) {
    func_02004ef4(a, (int)b, c, d, e, f, func_02003ac0);
}
