/* func_02087c94: stmfd-only prologue + ptr-null-check + helper(byte).
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r0, [r0]; cmp r0, #0
 *     addeq sp, sp, #4; ldmfdeq sp!, {pc}
 *     ldrb r0, [r0, #0x3c]
 *     bl func_0209503c(p[60])
 *     add sp, sp, #4; ldmfd sp!, {pc}
 */
extern void func_0209503c(unsigned char tracks, int, int value);

void func_02087c94(unsigned char **pp, int arg1, int arg2) {
    unsigned char *p = *pp;
    if (p == 0) return;
    func_0209503c(p[60], arg1, arg2);
}
