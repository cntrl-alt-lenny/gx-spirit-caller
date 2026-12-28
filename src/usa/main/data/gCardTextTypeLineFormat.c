/* gCardTextTypeLineFormat (16 bytes, 4-aligned): OS_SPrintf-style format string. "%s%s%s%s\n" (9 chars
 * + NUL, zero-padded to 16 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020c6c90-0x020c6ca0. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardTextTypeLineFormat[16] = "%s%s%s%s\n";
