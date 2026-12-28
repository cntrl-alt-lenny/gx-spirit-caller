/* gGsReportPublicIpKey (12 bytes, 4-aligned): string constant.
 * "publicip" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): GsReport_SendServerReport (relocs.txt from:0x0206621c kind:load
 * to:0x02101738).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101738-0x02101744.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportPublicIpKey[12] = "publicip";
