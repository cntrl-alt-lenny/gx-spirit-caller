/* gGsReportBroadcastAddressText (16 bytes, 4-aligned): string constant. "255.255.255.255" (15 chars +
 * NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x021016a4-0x021016b4. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportBroadcastAddressText[16] = "255.255.255.255";
