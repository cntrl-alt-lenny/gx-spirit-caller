/* gGpiBufferNotNullAssert (16 bytes, 4-aligned): string constant. "buffer != NULL" (14 chars + NUL,
 * zero-padded to 16 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x02101154-0x02101164. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBufferNotNullAssert[16] = "buffer != NULL";
