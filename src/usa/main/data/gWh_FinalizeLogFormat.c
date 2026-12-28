/* gWh_FinalizeLogFormat (28 bytes, 4-aligned): OS_SPrintf-style format string. "WH_Finalize, state =
 * %d\n" (24 chars + NUL, zero-padded to 28 bytes (automatic from array size > literal length)).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020c677c-0x020c6798. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWh_FinalizeLogFormat[28] = "WH_Finalize, state = %d\n";
