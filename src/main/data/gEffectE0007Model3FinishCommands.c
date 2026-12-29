/* gEffectE0007Model3FinishCommands (16 bytes, array shape, zero internal outgoing relocations):
 * opaque byte content -- reader is a DATA pointer table, invisible to the
 * pre-cm-restock-carve-10 function-only reader count. No shape-specific
 * structure imposed; matches this wave's canonical unsigned-char[] recipe for
 * array-shaped candidates with zero embedded pointers (cm-restock-carve-13,
 * following data_020b46b8.c's precedent).
 * No outgoing relocs in this span -- relocs.txt cross-checked over
 * 0x020cf3b0-0x020cf3c0.
 * Not const: ground truth section is .data (delinks.txt).
 */
unsigned char gEffectE0007Model3FinishCommands[16] = {
    0x73, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00, 0xff,
    0x00, 0x00, 0x00, 0xf0,
};
