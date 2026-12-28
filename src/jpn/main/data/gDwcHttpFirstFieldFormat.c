/* gDwcHttpFirstFieldFormat (4 bytes, 4-aligned): OS_SPrintf-style format string. "%s=" (3 chars +
 * NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020fe80c-0x020fe810. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcHttpFirstFieldFormat[4] = "%s=";
