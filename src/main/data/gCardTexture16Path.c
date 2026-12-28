/* gCardTexture16Path (20 bytes, 4-aligned): string constant.
 * "card/CARD_5tx16.bin" (19 chars + NUL).
 * Reader(s): Card_LoadTexture16 (relocs.txt from:0x0202bf8c kind:load
 * to:0x020c6ab4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6ab4-0x020c6ac8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardTexture16Path[20] = "card/CARD_5tx16.bin";
