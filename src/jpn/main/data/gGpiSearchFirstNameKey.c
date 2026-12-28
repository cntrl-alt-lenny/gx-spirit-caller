/* gGpiSearchFirstNameKey (12 bytes, 4-aligned): GameSpy-style key/value protocol token.
 * "\\firstname\\" (11 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x02100e00-0x02100e0c. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchFirstNameKey[12] = "\\firstname\\";
