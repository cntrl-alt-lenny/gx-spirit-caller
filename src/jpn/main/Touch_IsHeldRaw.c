/* Touch_IsHeldRaw: read pointer field at offset 0x24 of `data_02103c94`.
 *
 * Sibling of Sleep_IsDisabled (offset 0).
 *
 *     ldr r0, .L_xxxx
 *     ldr r0, [r0, #0x24]
 *     bx  lr
 * .L_xxxx: .word data_02103c94
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char data_02103c94[];

void *Touch_IsHeldRaw(void) {
    return *(void **)(data_02103c94 + 0x24);
}
