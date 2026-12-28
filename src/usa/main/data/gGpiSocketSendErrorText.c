/* gGpiSocketSendErrorText (40 bytes, 4-aligned): string constant. "There was an error sending on a
 * socket." (39 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x02100114-0x0210013c. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiSocketSendErrorText[40] = "There was an error sending on a socket.";
