/* gWhUnknownConnectModeFormat (28 bytes, 4-aligned): OS_SPrintf-style format string. "unknown connect
 * mode %d\n" (24 chars + NUL, zero-padded to 28 bytes (automatic from array size > literal length)).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020c6730-0x020c674c. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhUnknownConnectModeFormat[28] = "unknown connect mode %d\n";
