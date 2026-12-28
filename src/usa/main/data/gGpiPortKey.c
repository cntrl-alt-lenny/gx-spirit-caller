/* gGpiPortKey (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\port\\" (6 chars + NUL,
 * zero-padded to 8 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x021004d4-0x021004dc. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPortKey[8] = "\\port\\";
