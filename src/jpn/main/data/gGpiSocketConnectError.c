/* gGpiSocketConnectError (40 bytes, 4-aligned): string constant. "There was an error connecting a
 * socket." (39 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x02100b60-0x02100b88. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiSocketConnectError[40] = "There was an error connecting a socket.";
