/* func_02087c44: stmfd-only prologue + ptr-null-check + helper(field).
 *
 *     stmfd sp!, {lr}
 *     sub   sp, sp, #4
 *     ldr   r0, [r0]
 *     cmp   r0, #0
 *     addeq sp, sp, #4
 *     ldmfdeq sp!, {pc}
 *     ldrb  r0, [r0, #60]
 *     bl    helper
 *     add   sp, sp, #4
 *     ldmfd sp!, {pc}
 *
 * The `*.legacy_sp3.c` filename routes through 1.2/sp4 which emits `stmfd sp!, {lr}; sub sp, #4` for
 * 8-byte stack alignment (vs mwcc 2.0's `push {r3, lr}`).
 */
extern void SND_SetPlayerTempoRatio(unsigned char x, int);

void func_02087c44(unsigned char **pp, int arg1) {
    unsigned char *p = *pp;
    if (p == 0) return;
    SND_SetPlayerTempoRatio(p[60], arg1);
}
