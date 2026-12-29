/* gGpiLoginProofFormat (16 bytes, 4-aligned): OS_SPrintf-style format string. "%s%s%s%s%s%s" (12 chars
 * + NUL, zero-padded to 16 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x021003b8-0x021003c8. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginProofFormat[16] = "%s%s%s%s%s%s";
