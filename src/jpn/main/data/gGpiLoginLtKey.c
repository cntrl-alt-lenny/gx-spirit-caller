/* gGpiLoginLtKey (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\lt\\" (4 chars +
 * NUL, zero-padded to 8 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x021003a8-0x021003b0. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginLtKey[8] = "\\lt\\";
