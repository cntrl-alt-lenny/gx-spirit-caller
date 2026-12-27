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
