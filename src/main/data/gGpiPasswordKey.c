/* gGpiPasswordKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\password\\" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a8fc kind:load
 * to:0x02100814).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100814-0x02100820.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPasswordKey[12] = "\\password\\";
