/* gWhChannelLoadLog (28 bytes, 4-aligned): OS_SPrintf-style format string. "channel %d bratio =
 * 0x%x\n" (25 chars + NUL, zero-padded to 28 bytes (automatic from array size > literal length)).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020c66fc-0x020c6718. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhChannelLoadLog[28] = "channel %d bratio = 0x%x\n";
