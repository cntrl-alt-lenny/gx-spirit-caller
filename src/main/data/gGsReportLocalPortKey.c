/* gGsReportLocalPortKey (12 bytes, 4-aligned): string constant.
 * "localport" (9 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): GsReport_SendServerReport (relocs.txt from:0x02066204 kind:load
 * to:0x02101700).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101700-0x0210170c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportLocalPortKey[12] = "localport";
