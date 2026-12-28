/* gDArrayComparatorAssertText (12 bytes, 4-aligned): string constant. "comparator" (10 chars + NUL,
 * zero-padded to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020ffa50-0x020ffa5c. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDArrayComparatorAssertText[12] = "comparator";
