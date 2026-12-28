/* gCardPasswordPath (20 bytes, 4-aligned): string constant. "bin/CARD_Pass.bin" (17 chars + NUL, zero-
 * padded to 20 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020c69a8-0x020c69bc. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gCardPasswordPath[20] = "bin/CARD_Pass.bin";
