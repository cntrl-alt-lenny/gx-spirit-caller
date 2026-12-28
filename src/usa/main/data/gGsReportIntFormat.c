/* gGsReportIntFormat (4 bytes, 4-aligned): OS_SPrintf-style format string. "%d" (2 chars + NUL, zero-
 * padded to 4 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x021016b4-0x021016b8. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportIntFormat[4] = "%d";
