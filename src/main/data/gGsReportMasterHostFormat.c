/* gGsReportMasterHostFormat (32 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%s.master.gs.nintendowifi.net" (29 chars + NUL, zero-padded to 32 bytes
 * (automatic from array size > literal length)).
 * Reader(s): GsReport_InitReporting (relocs.txt from:0x02067848 kind:load
 * to:0x021017d0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021017d0-0x021017f0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportMasterHostFormat[32] = "%s.master.gs.nintendowifi.net";
