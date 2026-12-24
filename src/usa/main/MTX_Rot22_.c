/* MTX_Rot22_: 4-store helper — writes b, a, -a, b to p[0..3].
 *
 * Disassembly (12B, Thumb):
 *
 *     str r2, [r0, #0]    ; p[0] = b
 *     str r1, [r0, #4]    ; p[1] = a
 *     neg r1, r1         ; r1 = -a (in-place)
 *     str r1, [r0, #8]    ; p[2] = -a
 *     str r2, [r0, #12]   ; p[3] = b
 *     bx lr
 *
 * Written as `asm void` Thumb (same pattern as src/main/CpuSet.c);
 * the sprite code of overlay 2 calls it.
 */

#pragma thumb on

asm void MTX_Rot22_(int *matrix, int a, int b) {
    nofralloc
    str r2, [r0, #0]
    str r1, [r0, #4]
    neg r1, r1
    str r1, [r0, #8]
    str r2, [r0, #12]
    bx lr
}

#pragma thumb reset
