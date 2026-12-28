/* gGpiVideoCard1StringKey (20 bytes, 4-aligned): GameSpy-style key/value protocol token.
 * "\\videocard1string\\" (18 chars + NUL, zero-padded to 20 bytes (automatic from array size > literal
 * length)). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x021007b8-0x021007cc. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiVideoCard1StringKey[20] = "\\videocard1string\\";
