/* gCardTextureOffsetsPath (28 bytes, 4-aligned): string constant.
 * "card/CARD_5tx128_idx.bin" (24 chars + NUL, zero-padded to 28 bytes
 * (automatic from array size > literal length)).
 * Reader(s): CardData_Load (relocs.txt from:0x0202af28 kind:load
 * to:0x020c69a4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c69a4-0x020c69c0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardTextureOffsetsPath[28] = "card/CARD_5tx128_idx.bin";
