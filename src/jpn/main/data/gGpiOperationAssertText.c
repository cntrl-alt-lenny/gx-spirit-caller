/* gGpiOperationAssertText (20 bytes, 4-aligned): string constant. "operation != NULL" (17 chars + NUL,
 * zero-padded to 20 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x02100a60-0x02100a74. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiOperationAssertText[20] = "operation != NULL";
