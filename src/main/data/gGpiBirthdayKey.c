/* gGpiBirthdayKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\birthday\\" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_HandleProfileReply (relocs.txt from:0x0205b764 kind:load
 * to:0x021007d8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021007d8-0x021007e4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBirthdayKey[12] = "\\birthday\\";
