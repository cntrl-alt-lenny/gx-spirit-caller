/* gGpiNickKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\nick\\" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a8e8 kind:load
 * to:0x021007f4); Gpi_HandleProfileReply (relocs.txt from:0x0205b734 kind:load
 * to:0x021007f4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021007f4-0x021007fc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiNickKey[8] = "\\nick\\";
