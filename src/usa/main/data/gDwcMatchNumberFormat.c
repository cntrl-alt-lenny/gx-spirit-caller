/* gDwcMatchNumberFormat (4 bytes, 4-aligned): OS_SPrintf-style format string. "%u" (2 chars + NUL,
 * zero-padded to 4 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020ff888-0x020ff88c. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchNumberFormat[4] = "%u";
