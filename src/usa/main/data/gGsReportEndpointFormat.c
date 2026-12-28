/* gGsReportEndpointFormat (12 bytes, 4-aligned): OS_SPrintf-style format string. "%08X%04X" (8 chars +
 * NUL, zero-padded to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02101698-0x021016a4. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportEndpointFormat[12] = "%08X%04X";
