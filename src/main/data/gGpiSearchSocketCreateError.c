/* gGpiSearchSocketCreateError (40 bytes, 4-aligned): string constant.
 * "There was an error creating a socket." (37 chars + NUL, zero-padded to
 * 40 bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_ConnectSearchServer (relocs.txt from:0x0205fd74 kind:load
 * to:0x021010e8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021010e8-0x02101110.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchSocketCreateError[40] = "There was an error creating a socket.";
