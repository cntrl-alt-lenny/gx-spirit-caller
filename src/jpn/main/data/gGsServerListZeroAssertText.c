/* gGsServerListZeroAssertText (4 bytes, 4-aligned): string constant. "0" (1 chars + NUL, zero-padded
 * to 4 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x02101cf4-0x02101cf8. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGsServerListZeroAssertText[4] = "0";
