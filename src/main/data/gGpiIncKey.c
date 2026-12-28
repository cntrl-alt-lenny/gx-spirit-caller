/* gGpiIncKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\inc\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a960 kind:load
 * to:0x021008ec); Gpi_SetProfileNumericField (relocs.txt from:0x0205ae38 kind:load
 * to:0x021008ec); Gpi_HandleProfileReply (relocs.txt from:0x0205b788 kind:load
 * to:0x021008ec).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021008ec-0x021008f4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiIncKey[8] = "\\inc\\";
