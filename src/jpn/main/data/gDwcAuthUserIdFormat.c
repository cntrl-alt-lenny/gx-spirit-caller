/* gDwcAuthUserIdFormat (8 bytes, 4-aligned): OS_SPrintf-style format string. "%013llu" (7 chars +
 * NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020fe65c-0x020fe664. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthUserIdFormat[8] = "%013llu";
