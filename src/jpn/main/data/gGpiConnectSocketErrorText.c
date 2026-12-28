/* gGpiConnectSocketErrorText (40 bytes, 4-aligned): string constant. "There was an error connecting a
 * socket." (39 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x02100638-0x02100660. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectSocketErrorText[40] = "There was an error connecting a socket.";
