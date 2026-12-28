/* gGpiTransferIdFormat (12 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%d %u %u" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_HandleTransferHeader (relocs.txt from:0x0205fe14 kind:load
 * to:0x021011c4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021011c4-0x021011d0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiTransferIdFormat[12] = "%d %u %u";
