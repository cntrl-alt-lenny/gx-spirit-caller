/* gGpiConnectionRefusedError (40 bytes, 4-aligned): string constant.
 * "The server has refused the connection." (38 chars + NUL, zero-padded to
 * 40 bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_PollServerConnect (relocs.txt from:0x020589f8 kind:load
 * to:0x02100370).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100370-0x02100398.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectionRefusedError[40] = "The server has refused the connection.";
