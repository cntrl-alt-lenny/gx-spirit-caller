/* gGpiServerMessageIdKey (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\id\\" (4
 * chars + NUL, zero-padded to 8 bytes (automatic from array size > literal length)). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020ffdc8-0x020ffdd0. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiServerMessageIdKey[8] = "\\id\\";
