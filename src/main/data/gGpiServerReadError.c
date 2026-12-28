/* gGpiServerReadError (44 bytes, 4-aligned): string constant.
 * "There was an error reading from the server." (43 chars + NUL).
 * Reader(s): Gpi_ProcessServerMessages (relocs.txt from:0x0205656c kind:load
 * to:0x020ffe58).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffe58-0x020ffe84.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiServerReadError[44] = "There was an error reading from the server.";
