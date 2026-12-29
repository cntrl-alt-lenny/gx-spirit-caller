/* gGpiSearchLastNameKey (12 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\lastname\\"
 * (10 chars + NUL, zero-padded to 12 bytes (automatic from array size > literal length)). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02100e0c-0x02100e18. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchLastNameKey[12] = "\\lastname\\";
