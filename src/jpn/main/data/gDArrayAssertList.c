/* gDArrayAssertList (12 bytes, 4-aligned): string constant. "array->list" (11 chars + NUL). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020ffa90-0x020ffa9c. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDArrayAssertList[12] = "array->list";
