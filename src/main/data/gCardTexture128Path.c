/* gCardTexture128Path (24 bytes, 4-aligned): string constant.
 * "card/CARD_5tx128.bin" (20 chars + NUL, zero-padded to 24 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Card_LoadTexture128 (relocs.txt from:0x0202c024 kind:load
 * to:0x020c6ac8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6ac8-0x020c6ae0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardTexture128Path[24] = "card/CARD_5tx128.bin";
