/* gWhOldStateFormat (8 bytes, 4-aligned): OS_SPrintf-style format string. "%s -> " (6 chars + NUL,
 * zero-padded to 8 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020c63a8-0x020c63b0. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gWhOldStateFormat[8] = "%s -> ";
