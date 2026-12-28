/* gGpiFatalKey (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\fatal\\" (7 chars +
 * NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x021002e8-0x021002f0. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiFatalKey[8] = "\\fatal\\";
