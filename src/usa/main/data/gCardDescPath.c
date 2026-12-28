/* gCardDescPath (20 bytes, 4-aligned): string constant. "bin/CARD_Desc_#.bin" (19 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020c696c-0x020c6980. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardDescPath[20] = "bin/CARD_Desc_#.bin";
