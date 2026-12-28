/* gGpiChcKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\chc\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a968 kind:load
 * to:0x021008fc); Gpi_SetProfileNumericField (relocs.txt from:0x0205ae40 kind:load
 * to:0x021008fc); Gpi_HandleProfileReply (relocs.txt from:0x0205b790 kind:load
 * to:0x021008fc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021008fc-0x02100904.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiChcKey[8] = "\\chc\\";
