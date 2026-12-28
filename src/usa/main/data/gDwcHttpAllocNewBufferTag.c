/* gDwcHttpAllocNewBufferTag (16 bytes, 4-aligned): string constant. "ALLOC newptr" (12 chars + NUL,
 * zero-padded to 16 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020fe7d0-0x020fe7e0. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcHttpAllocNewBufferTag[16] = "ALLOC newptr";
