/* gDwcMatchFilterFormat (12 bytes, 4-aligned): OS_SPrintf-style format string. "%s and (%s)" (11 chars
 * + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020ff964-0x020ff970. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchFilterFormat[12] = "%s and (%s)";
