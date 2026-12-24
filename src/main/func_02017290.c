/* func_02017290: read pointer field at offset 0xbb8 of `gSharedState`.
 *
 * Sibling of Sleep_IsDisabled (offset 0). Brief 017 cluster propagation +
 * literal-substitution exception (offset = 0xbb8).
 *
 *     ldr r0, .L_xxxx
 *     ldr r0, [r0, #0xbb8]
 *     bx  lr
 * .L_xxxx: .word gSharedState
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char gSharedState[];

void *func_02017290(void) {
    return *(void **)(gSharedState + 0xbb8);
}
