/* gGameTextIndexPath (20 bytes, 4-aligned): string constant.
 * "bin/GAME_Indx_#.bin" (19 chars + NUL).
 * Reader(s): GameText_Load (relocs.txt from:0x0202c0b4 kind:load
 * to:0x020c6af4); GameText_Get (relocs.txt from:0x0202c1a0 kind:load
 * to:0x020c6af4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6af4-0x020c6b08.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGameTextIndexPath[20] = "bin/GAME_Indx_#.bin";
