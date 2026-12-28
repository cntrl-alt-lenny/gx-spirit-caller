/* gLzPathMarker (4 bytes, 4-aligned): string constant. ".LZ" (3 chars + NUL). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020c3e64-0x020c3e68. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gLzPathMarker[4] = ".LZ";
