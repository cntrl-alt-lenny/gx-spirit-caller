/* gMinusNanLowerText (8 bytes, 4-aligned): string constant. "-nan" (4 chars + NUL, zero-padded to 8
 * bytes (automatic from array size > literal length)). No outgoing relocs in this span (plain text,
 * not pointers) -- relocs.txt cross-checked over 0x021029a8-0x021029b0. Not const: ground truth
 * section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gMinusNanLowerText[8] = "-nan";
