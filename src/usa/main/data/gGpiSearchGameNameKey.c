/* gGpiSearchGameNameKey (12 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\gamename\\"
 * (10 chars + NUL, zero-padded to 12 bytes (automatic from array size > literal length)). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02100eb4-0x02100ec0. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchGameNameKey[12] = "\\gamename\\";
