/* gGsReportUnknownName (8 bytes, 4-aligned): string constant.
 * "unknown" (7 chars + NUL).
 * Reader(s): GsReport_AppendTextFields (relocs.txt from:0x020669b8 kind:load
 * to:0x02101764); GsReport_AppendGroupValues (relocs.txt from:0x02066d38 kind:load
 * to:0x02101764).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101764-0x0210176c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportUnknownName[8] = "unknown";
