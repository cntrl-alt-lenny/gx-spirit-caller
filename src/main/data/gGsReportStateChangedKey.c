/* gGsReportStateChangedKey (16 bytes, 4-aligned): string constant.
 * "statechanged" (12 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): GsReport_SendServerReport (relocs.txt from:0x02066214 kind:load
 * to:0x0210171c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210171c-0x0210172c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportStateChangedKey[16] = "statechanged";
