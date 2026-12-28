/* gCardDescPath (20 bytes, 4-aligned): string constant.
 * "bin/CARD_Desc_#.bin" (19 chars + NUL).
 * Reader(s): Card_ReadText (relocs.txt from:0x0202b314 kind:load
 * to:0x020c6a4c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6a4c-0x020c6a60.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardDescPath[20] = "bin/CARD_Desc_#.bin";
