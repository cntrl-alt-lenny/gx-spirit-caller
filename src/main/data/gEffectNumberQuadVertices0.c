/* gEffectNumberQuadVertices0 (24 bytes, array shape, zero internal outgoing relocations):
 * opaque byte content -- reader is a DATA pointer table, invisible to the
 * pre-cm-restock-carve-10 function-only reader count. No shape-specific
 * structure imposed; matches this wave's canonical unsigned-char[] recipe for
 * array-shaped candidates with zero embedded pointers (cm-restock-carve-13,
 * following data_020b46b8.c's precedent).
 * No outgoing relocs in this span -- relocs.txt cross-checked over
 * 0x020d69c0-0x020d69d8.
 * Not const: ground truth section is .data (delinks.txt).
 */
unsigned char gEffectNumberQuadVertices0[24] = {
    0xa0, 0xff, 0x60, 0x00, 0x00, 0x00, 0xa0, 0xff, 0xa0, 0xff, 0x00, 0x00,
    0x60, 0x00, 0xa0, 0xff, 0x00, 0x00, 0x60, 0x00, 0x60, 0x00, 0x00, 0x00,
};
