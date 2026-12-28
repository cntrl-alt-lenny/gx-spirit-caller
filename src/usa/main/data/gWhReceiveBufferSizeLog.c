/* gWhReceiveBufferSizeLog (24 bytes, 4-aligned): OS_SPrintf-style format string. "recv buffer size =
 * %d\n" (22 chars + NUL, zero-padded to 24 bytes (automatic from array size > literal length)).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020c64d4-0x020c64ec. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhReceiveBufferSizeLog[24] = "recv buffer size = %d\n";
