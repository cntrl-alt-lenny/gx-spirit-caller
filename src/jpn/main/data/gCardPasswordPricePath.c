/* gCardPasswordPricePath (20 bytes, 4-aligned): string constant. "bin/CARD_PwCost.bin" (19 chars +
 * NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020c6a00-0x020c6a14. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardPasswordPricePath[20] = "bin/CARD_PwCost.bin";
