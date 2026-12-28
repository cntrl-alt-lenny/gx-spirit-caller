/* gGpiReceiveTotalLogFormat (20 bytes, 4-aligned): OS_SPrintf-style format string. "RECVTOTL(%s):
 * %d\n" (17 chars + NUL, zero-padded to 20 bytes (automatic from array size > literal length)).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x021000d4-0x021000e8. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiReceiveTotalLogFormat[20] = "RECVTOTL(%s): %d\n";
