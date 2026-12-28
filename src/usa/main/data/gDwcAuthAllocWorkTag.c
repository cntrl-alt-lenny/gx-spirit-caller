/* gDwcAuthAllocWorkTag (16 bytes, 4-aligned): string constant. "ALLOC DWCauth" (13 chars + NUL, zero-
 * padded to 16 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020fe59c-0x020fe5ac. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthAllocWorkTag[16] = "ALLOC DWCauth";
