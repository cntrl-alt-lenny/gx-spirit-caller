/* gCardSortPath (20 bytes, 4-aligned): string constant.
 * "bin/CARD_Sort_#.bin" (19 chars + NUL).
 * Reader(s): CardData_Load (relocs.txt from:0x0202af34 kind:load
 * to:0x020c69e8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c69e8-0x020c69fc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardSortPath[20] = "bin/CARD_Sort_#.bin";
