/* gGpiPicKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\pic\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a954 kind:load
 * to:0x021008d4); Gpi_SetProfileNumericField (relocs.txt from:0x0205ae2c kind:load
 * to:0x021008d4); Gpi_HandleProfileReply (relocs.txt from:0x0205b77c kind:load
 * to:0x021008d4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021008d4-0x021008dc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPicKey[8] = "\\pic\\";
