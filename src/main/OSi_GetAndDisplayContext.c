/* OSi_GetAndDisplayContext: 2-bl arg-preserving thunk (W-E / C-12). Calls
 * OSi_SetExContext(x) then OSi_DisplayExContext() and returns x.
 *
 *     stmdb sp!, {r0, lr}
 *     bl    OSi_SetExContext
 *     bl    OSi_DisplayExContext
 *     ldmia sp!, {r0, lr}
 *     bx    lr
 *
 * Same C-12 inline-asm recipe as OSi_AlarmHandler. Default `.c`
 * routing (mwcc 2.0/sp1p5).
 */

extern void OSi_SetExContext(int x);
extern void OSi_DisplayExContext(void);

asm void OSi_GetAndDisplayContext(int x) {
    nofralloc
    stmdb sp!, {r0, lr}
    bl    OSi_SetExContext
    bl    OSi_DisplayExContext
    ldmia sp!, {r0, lr}
    bx    lr
}
