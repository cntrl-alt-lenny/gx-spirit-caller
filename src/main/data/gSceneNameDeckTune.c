/* gSceneNameDeckTune (16 bytes, array shape, zero internal outgoing relocations):
 * opaque byte content -- reader is a DATA pointer table, invisible to the
 * pre-cm-restock-carve-10 function-only reader count. No shape-specific
 * structure imposed; matches this wave's canonical unsigned-char[] recipe for
 * array-shaped candidates with zero embedded pointers (cm-restock-carve-13,
 * following data_020b46b8.c's precedent).
 * No outgoing relocs in this span -- relocs.txt cross-checked over
 * 0x020c4188-0x020c4198.
 * Not const: ground truth section is .data (delinks.txt).
 */
unsigned char gSceneNameDeckTune[16] = {
    0x83, 0x66, 0x83, 0x62, 0x83, 0x4c, 0x83, 0x60, 0x83, 0x85, 0x81, 0x5b,
    0x83, 0x93, 0x00, 0x00,
};
