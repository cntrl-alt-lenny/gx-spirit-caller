/* Scene_GetMode: read pointer field at offset 0xb64 of `gSharedState`.
 *
 * Sibling of Sleep_IsDisabled — same `return *(data + N)` shape with a
 * non-zero offset. Brief 017 cluster-propagation surfaced this as a
 * candidate; the literal-substitution rule from brief 016 PR applies
 * (template has offset 0; this sibling has offset 0xb64).
 *
 *     ldr r0, .L_02000cc0
 *     ldr r0, [r0, #0xb64]
 *     bx  lr
 * .L_02000cc0: .word gSharedState
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char gSharedState[];

void *Scene_GetMode(void) {
    return *(void **)(gSharedState + 0xb64);
}
