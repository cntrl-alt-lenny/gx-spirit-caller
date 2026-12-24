/* func_0202c94c: read pointer field at offset 0x24 of `gCardText`.
 *
 * Sibling of Sleep_IsDisabled (offset 0).
 *
 *     ldr r0, .L_xxxx
 *     ldr r0, [r0, #0x24]
 *     bx  lr
 * .L_xxxx: .word gCardText
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char gCardText[];

void *func_0202c94c(void) {
    return *(void **)(gCardText + 0x24);
}
