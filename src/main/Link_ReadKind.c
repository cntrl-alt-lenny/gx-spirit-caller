/* Link_ReadKind: returns the value stored at `gLinkKind`.
 * The link routines switch on this mode.
 *
 *     ldr r0, .L_020498fc
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 *   .L_020498fc: .word gLinkKind
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern int gLinkKind;

int Link_ReadKind(void) {
    return gLinkKind;
}
