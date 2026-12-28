/* gGpiBufferPosAssertText (12 bytes, 4-aligned): string constant.
 * "pos >= 0" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_FlushOutputBuffer (relocs.txt from:0x02057af4 kind:load
 * to:0x021000e8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021000e8-0x021000f4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBufferPosAssertText[12] = "pos >= 0";
