/* gGpiUpdateUiCommandHeader (20 bytes, 4-aligned): GameSpy-style key/value protocol token.
 * "\\updateui\\\\sesskey\\" (19 chars + NUL). Reader(s): No outgoing relocs in this span (plain text,
 * not pointers) -- relocs.txt cross-checked over 0x021008e4-0x021008f8. Not const: ground truth
 * section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiUpdateUiCommandHeader[20] = "\\updateui\\\\sesskey\\";
