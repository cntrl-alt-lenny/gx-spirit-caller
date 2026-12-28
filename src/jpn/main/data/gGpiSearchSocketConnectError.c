/* gGpiSearchSocketConnectError (40 bytes, 4-aligned): string constant. "There was an error connecting
 * a socket." (39 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers)
 * -- relocs.txt cross-checked over 0x021010b4-0x021010dc. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchSocketConnectError[40] = "There was an error connecting a socket.";
