/* gGpFirstNameKey (12 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\firstname\\" (11
 * chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100740-0x0210074c. Not const: ground truth section is .data (delinks.txt);
 * matches this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpFirstNameKey[12] = "\\firstname\\";
