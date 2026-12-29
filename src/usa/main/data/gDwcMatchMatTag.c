/* gDwcMatchMatTag (4 bytes, 4-aligned): string constant. "MAT" (3 chars + NUL). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020ff904-0x020ff908. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchMatTag[4] = "MAT";
