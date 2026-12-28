/* gGpiFromProfileIdKey (16 bytes, 4-aligned): GameSpy-style key/value protocol token.
 * "\\fromprofileid\\" (15 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x020fffac-0x020fffbc. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiFromProfileIdKey[16] = "\\fromprofileid\\";
