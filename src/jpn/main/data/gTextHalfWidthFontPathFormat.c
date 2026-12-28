/* gTextHalfWidthFontPathFormat (16 bytes, 4-aligned): OS_SPrintf-style format string. "/font/%s.bin"
 * (12 chars + NUL, zero-padded to 16 bytes (automatic from array size > literal length)). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020c3d44-0x020c3d54. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gTextHalfWidthFontPathFormat[16] = "/font/%s.bin";
