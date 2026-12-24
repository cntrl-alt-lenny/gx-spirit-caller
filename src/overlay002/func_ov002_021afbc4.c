/* func_ov002_021afbc4: read the count at offset 0xc of `data_ov002_022cdc78`.
 *
 * Sibling of Sleep_IsDisabled (offset 0). Brief 017 cluster propagation +
 * literal-substitution exception (offset = 0xc).
 *
 *     ldr r0, .L_xxxx
 *     ldr r0, [r0, #0xc]
 *     bx  lr
 * .L_xxxx: .word data_ov002_022cdc78
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char data_ov002_022cdc78[];

int func_ov002_021afbc4(void) {
    return *(int *)(data_ov002_022cdc78 + 0xc);
}
