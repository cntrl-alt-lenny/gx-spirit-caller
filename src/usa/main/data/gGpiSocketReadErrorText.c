/* gGpiSocketReadErrorText (44 bytes, 4-aligned): string constant. "There was an error reading from a
 * socket." (41 chars + NUL, zero-padded to 44 bytes (automatic from array size > literal length)).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x02100084-0x021000b0. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSocketReadErrorText[44] = "There was an error reading from a socket.";
