/* gGpiBirthdayKey (12 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\birthday\\" (10
 * chars + NUL, zero-padded to 12 bytes (automatic from array size > literal length)). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x021006f8-0x02100704. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBirthdayKey[12] = "\\birthday\\";
