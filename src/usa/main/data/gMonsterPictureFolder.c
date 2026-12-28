/* gMonsterPictureFolder (12 bytes, 4-aligned): file/archive path string. "/monmini/" (9 chars + NUL,
 * zero-padded to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020c67d4-0x020c67e0. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gMonsterPictureFolder[12] = "/monmini/";
