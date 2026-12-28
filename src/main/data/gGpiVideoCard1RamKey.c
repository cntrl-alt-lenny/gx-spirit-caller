/* gGpiVideoCard1RamKey (16 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\videocard1ram\\" (15 chars + NUL).
 * Reader(s): Gpi_SetProfileNumericField (relocs.txt from:0x0205ae18 kind:load
 * to:0x02100958).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100958-0x02100968.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiVideoCard1RamKey[16] = "\\videocard1ram\\";
