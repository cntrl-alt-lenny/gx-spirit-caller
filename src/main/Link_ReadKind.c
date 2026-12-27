/* Link_ReadKind: returns the value stored at `data_0219b2b8`.
 * The link routines switch on this mode.
 *
 *     ldr r0, .L_020498fc
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 *   .L_020498fc: .word data_0219b2b8
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern int data_0219b2b8;

int Link_ReadKind(void) {
    return data_0219b2b8;
}
