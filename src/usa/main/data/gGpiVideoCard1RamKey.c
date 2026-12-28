/* gGpiVideoCard1RamKey (16 bytes, 4-aligned): GameSpy-style key/value protocol token.
 * "\\videocard1ram\\" (15 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x02100878-0x02100888. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiVideoCard1RamKey[16] = "\\videocard1ram\\";
