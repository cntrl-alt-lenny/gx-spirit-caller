/* gGpiInvalidOperationTypeLog (72 bytes, 4-aligned): OS_SPrintf-style format string.
 * "gpiProcessOperation was passed an operation with an invalid type (%d)\n" (70 chars + NUL, zero-
 * padded to 72 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x021009ac-0x021009f4. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiInvalidOperationTypeLog[72] = "gpiProcessOperation was passed an operation with an invalid type (%d)\n";
