/* func_ov002_021afae4: read the count at offset 0xc of `data_ov002_022cdb98`.
 *
 * Sibling of Sleep_IsDisabled (offset 0).
 *
 *     ldr r0, .L_xxxx
 *     ldr r0, [r0, #0xc]
 *     bx  lr
 * .L_xxxx: .word data_ov002_022cdb98
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char data_ov002_022cdb98[];

int func_ov002_021afae4(void) {
    return *(int *)(data_ov002_022cdb98 + 0xc);
}
