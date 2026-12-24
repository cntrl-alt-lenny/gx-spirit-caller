/* NNS_SndArcSetCurrent: atomic-style swap of gSndArcCurrent; return previous value.
 *
 *     ldr r1, .L_02089414
 *     ldr r2, [r1, #0x0]       ; old = *p
 *     str r0, [r1, #0x0]       ; *p = arg
 *     mov r0, r2               ; return old
 *     bx  lr
 *  .L_02089414: .word gSndArcCurrent
 */

extern int gSndArcCurrent;

int NNS_SndArcSetCurrent(int new_val) {
    int old = gSndArcCurrent;
    gSndArcCurrent = new_val;
    return old;
}
