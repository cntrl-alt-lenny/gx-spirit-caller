/* NNS_SndSetMonoFlag: stmfd-only prologue + if-else 2 helpers.
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     cmp r0, #0; beq L_zero
 *     mov r0, #0x40; bl SND_SetMasterPan(0x40)
 *     add sp, sp, #4; ldmia sp!, {pc}
 *     L_zero: bl SND_ResetMasterPan()
 *     add sp, sp, #4; ldmia sp!, {pc}
 */
extern void SND_SetMasterPan(int n);
extern void SND_ResetMasterPan(void);

void NNS_SndSetMonoFlag(int n) {
    if (n != 0) {
        SND_SetMasterPan(0x40);
    } else {
        SND_ResetMasterPan();
    }
}
