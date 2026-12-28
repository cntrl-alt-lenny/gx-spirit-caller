/* gGameTextIndexPath (20 bytes, 4-aligned): string constant. "bin/GAME_Indx_#.bin" (19 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020c6a14-0x020c6a28. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGameTextIndexPath[20] = "bin/GAME_Indx_#.bin";
