/* Link_ReadKind: returns the value stored at `gLinkKind`.
 * The link routines switch on this mode.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern int gLinkKind;

int Link_ReadKind(void) {
    return gLinkKind;
}
