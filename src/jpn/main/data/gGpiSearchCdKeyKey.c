/* gGpiSearchCdKeyKey (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\cdkey\\" (7
 * chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100e7c-0x02100e84. Not const: ground truth section is .data (delinks.txt);
 * matches this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchCdKeyKey[8] = "\\cdkey\\";
