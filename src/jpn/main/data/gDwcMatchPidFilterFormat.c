/* gDwcMatchPidFilterFormat (8 bytes, 4-aligned): OS_SPrintf-style format string. "%s = %u" (7 chars +
 * NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020ff970-0x020ff978. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchPidFilterFormat[8] = "%s = %u";
