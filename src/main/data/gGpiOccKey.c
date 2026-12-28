/* gGpiOccKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\occ\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a958 kind:load
 * to:0x021008dc); Gpi_SetProfileNumericField (relocs.txt from:0x0205ae30 kind:load
 * to:0x021008dc); Gpi_HandleProfileReply (relocs.txt from:0x0205b780 kind:load
 * to:0x021008dc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021008dc-0x021008e4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiOccKey[8] = "\\occ\\";
