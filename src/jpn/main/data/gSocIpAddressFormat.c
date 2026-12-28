/* gSocIpAddressFormat (12 bytes, 4-aligned): OS_SPrintf-style format string. "%d.%d.%d.%d" (11 chars +
 * NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x02101db4-0x02101dc0. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gSocIpAddressFormat[12] = "%d.%d.%d.%d";
