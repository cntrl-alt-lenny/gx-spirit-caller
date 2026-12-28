/* gGpiI1Key (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\i1\\" (4 chars + NUL,
 * zero-padded to 8 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x02100824-0x0210082c. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiI1Key[8] = "\\i1\\";
