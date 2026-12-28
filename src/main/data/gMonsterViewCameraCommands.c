/* gMonsterViewCameraCommands (44 bytes, array shape, zero internal outgoing relocations):
 * opaque byte content -- reader is a DATA pointer table, invisible to the
 * pre-cm-restock-carve-10 function-only reader count. No shape-specific
 * structure imposed; matches this wave's canonical unsigned-char[] recipe for
 * array-shaped candidates with zero embedded pointers (cm-restock-carve-13,
 * following data_020b46b8.c's precedent).
 * No outgoing relocs in this span -- relocs.txt cross-checked over
 * 0x020f7a38-0x020f7a64.
 * Not const: ground truth section is .data (delinks.txt).
 */
unsigned char gMonsterViewCameraCommands[44] = {
    0x00, 0x00, 0x00, 0x21, 0x02, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x29,
    0x1f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x24,
    0x00, 0x00, 0x28, 0x00, 0xd0, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22,
    0x00, 0x00, 0x28, 0x00, 0x40, 0x00, 0x00, 0x00,
};
