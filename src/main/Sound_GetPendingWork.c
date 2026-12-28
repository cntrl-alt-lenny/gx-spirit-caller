/* Sound_GetPendingWork: combine 2 halfword globals + a call result into
 * a 2-bit flag word.
 *
 *     stmdb sp!, {r4, lr}
 *     ldr   r1, .L_02037afc                ; gSoundLoadState
 *     ldr   r0, .L_02037b00                ; gSoundLoadState_IsBusy
 *     ldrh  r1, [r1, #0x0]
 *     ldrh  r0, [r0, #0x0]
 *     mov   r4, #0x0
 *     orr   r0, r1, r0
 *     cmp   r0, #0x0
 *     movgt r4, #0x1
 *     bl    Sound_GetStreamShortageLevel
 *     cmp   r0, #0x0
 *     orrne r4, r4, #0x2
 *     mov   r0, r4
 *     ldmia sp!, {r4, pc}
 *  .L_02037afc: .word gSoundLoadState
 *  .L_02037b00: .word gSoundLoadState_IsBusy
 */

extern unsigned short gSoundLoadState;
extern unsigned short gSoundLoadState_IsBusy;
extern int            Sound_GetStreamShortageLevel(void);

int Sound_GetPendingWork(void) {
    int flags = 0;
    if ((int)(gSoundLoadState | gSoundLoadState_IsBusy) > 0) flags = 1;
    if (Sound_GetStreamShortageLevel() != 0) flags |= 2;
    return flags;
}
