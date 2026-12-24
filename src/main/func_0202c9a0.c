/* func_0202c9a0: read pointer field at offset 0x24 of `gCardText`.
 *
 * Sibling of Sleep_IsDisabled (offset 0). Brief 017 cluster propagation +
 * literal-substitution exception (offset = 0x24).
 *
 *     ldr r0, .L_xxxx
 *     ldr r0, [r0, #0x24]
 *     bx  lr
 * .L_xxxx: .word gCardText
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char gCardText[];

void *func_0202c9a0(void) {
    return *(void **)(gCardText + 0x24);
}
