/* gWhParentFoundLog (16 bytes, 4-aligned): string constant. "parent find\n" (12 chars + NUL, zero-
 * padded to 16 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020c6580-0x020c6590. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gWhParentFoundLog[16] = "parent find\n";
