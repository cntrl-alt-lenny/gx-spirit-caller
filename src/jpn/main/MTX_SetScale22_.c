/* MTX_SetScale22_: struct-zero-init helper — writes a, 0, 0, b to p[0..3].
 *
 * Disassembly (12B, Thumb):
 *
 *     stmia r0!, {r1}     ; *p++ = a
 *     mov r1, #0
 *     str r2, [r0, #8]    ; old_p[3] = b (= *(p+8) since p has advanced 4)
 *     mov r2, #0
 *     stmia r0!, {r1, r2} ; *p++ = 0; *p++ = 0
 *     bx lr
 *
 * Net memory layout at original r0: [a, 0, 0, b].
 *
 * Written as `asm void` Thumb (same pattern as src/main/CpuSet.c);
 * the sprite code of overlay 2 calls it.
 */

#pragma thumb on

asm void MTX_SetScale22_(int *matrix, int a, int b) {
    nofralloc
    stmia r0!, {r1}
    mov r1, #0
    str r2, [r0, #8]
    mov r2, #0
    stmia r0!, {r1, r2}
    bx lr
}

#pragma thumb reset
