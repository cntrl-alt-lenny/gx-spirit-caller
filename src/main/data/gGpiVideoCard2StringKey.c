/* gGpiVideoCard2StringKey (20 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\videocard2string\\" (18 chars + NUL, zero-padded to 20 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a93c kind:load
 * to:0x021008ac).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021008ac-0x021008c0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiVideoCard2StringKey[20] = "\\videocard2string\\";
