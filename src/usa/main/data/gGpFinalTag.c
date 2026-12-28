/* gGpFinalTag (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\final\\" (7 chars +
 * NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020ffb6c-0x020ffb74. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpFinalTag[8] = "\\final\\";
