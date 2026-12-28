/* gGpiAimKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\aim\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a950 kind:load
 * to:0x021008cc); Gpi_HandleProfileReply (relocs.txt from:0x0205b778 kind:load
 * to:0x021008cc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021008cc-0x021008d4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiAimKey[8] = "\\aim\\";
