/* gWhUnknownIndicateLog (32 bytes, 4-aligned): OS_SPrintf-style format string. "unknown indicate,
 * state = %d\n" (29 chars + NUL, zero-padded to 32 bytes (automatic from array size > literal
 * length)). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020c6450-0x020c6470. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhUnknownIndicateLog[32] = "unknown indicate, state = %d\n";
