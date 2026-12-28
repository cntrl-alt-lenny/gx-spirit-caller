/* gGpiListenError (44 bytes, 4-aligned): string constant.
 * "There was an error listening on a socket." (41 chars + NUL, zero-padded
 * to 44 bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_OpenConnectionSockets (relocs.txt from:0x02059cfc kind:load
 * to:0x02100668).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100668-0x02100694.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiListenError[44] = "There was an error listening on a socket.";
