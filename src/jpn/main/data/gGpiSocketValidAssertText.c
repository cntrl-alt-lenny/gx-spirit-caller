/* gGpiSocketValidAssertText (24 bytes, 4-aligned): string constant. "sock != INVALID_SOCKET" (22 chars
 * + NUL, zero-padded to 24 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02100020-0x02100038. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSocketValidAssertText[24] = "sock != INVALID_SOCKET";
