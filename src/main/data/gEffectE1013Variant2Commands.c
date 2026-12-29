/* gEffectE1013Variant2Commands (20 bytes, array shape, zero internal outgoing relocations):
 * opaque byte content -- reader is a DATA pointer table, invisible to the
 * pre-cm-restock-carve-10 function-only reader count. No shape-specific
 * structure imposed; matches this wave's canonical unsigned-char[] recipe for
 * array-shaped candidates with zero embedded pointers (cm-restock-carve-13,
 * following data_020b46b8.c's precedent).
 * No outgoing relocs in this span -- relocs.txt cross-checked over
 * 0x020d276c-0x020d2780.
 * Not const: ground truth section is .data (delinks.txt).
 */
unsigned char gEffectE1013Variant2Commands[20] = {
    0x56, 0x00, 0x2e, 0xf5, 0x0c, 0x00, 0x2a, 0xf5, 0x00, 0x00, 0x00, 0x11,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
