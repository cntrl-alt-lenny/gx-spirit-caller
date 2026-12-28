/* gGsServerListAssertText (16 bytes, 4-aligned): string constant. "slist != NULL" (13 chars + NUL,
 * zero-padded to 16 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x02101d38-0x02101d48. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGsServerListAssertText[16] = "slist != NULL";
