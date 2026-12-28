/* gGt2SocketAssertText (8 bytes, 4-aligned): string constant. "socket" (6 chars + NUL, zero-padded to
 * 8 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x021013fc-0x02101404. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGt2SocketAssertText[8] = "socket";
