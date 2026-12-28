/* gGpiServerErrorTag (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\error\\" (7
 * chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101234-0x0210123c. Not const: ground truth section is .data (delinks.txt);
 * matches this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiServerErrorTag[8] = "\\error\\";
