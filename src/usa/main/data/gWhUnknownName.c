/* gWhUnknownName (4 bytes, 4-aligned): string constant. "N/A" (3 chars + NUL). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020c63a4-0x020c63a8. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhUnknownName[4] = "N/A";
