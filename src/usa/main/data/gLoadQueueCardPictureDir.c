/* gLoadQueueCardPictureDir (12 bytes, 4-aligned): file/archive path string. "/card24/" (8 chars + NUL,
 * zero-padded to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020c67e0-0x020c67ec. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gLoadQueueCardPictureDir[12] = "/card24/";
