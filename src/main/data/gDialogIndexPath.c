/* gDialogIndexPath (20 bytes, 4-aligned): string constant.
 * "bin/DLG_Indx_#.bin" (18 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): CardData_Load (relocs.txt from:0x0202af38 kind:load
 * to:0x020c69fc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c69fc-0x020c6a10.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDialogIndexPath[20] = "bin/DLG_Indx_#.bin";
