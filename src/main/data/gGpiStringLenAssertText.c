/* gGpiStringLenAssertText (16 bytes, 4-aligned): string constant.
 * "stringLen >= 0" (14 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_AppendBytes (relocs.txt from:0x0205819c kind:load
 * to:0x02100250).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100250-0x02100260.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiStringLenAssertText[16] = "stringLen >= 0";
