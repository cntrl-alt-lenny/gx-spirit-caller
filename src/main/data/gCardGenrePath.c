/* gCardGenrePath (20 bytes, 4-aligned): string constant.
 * "bin/CARD_Genre.bin" (18 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Card_ReadGenres (relocs.txt from:0x0202b3d0 kind:load
 * to:0x020c6a60).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6a60-0x020c6a74.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardGenrePath[20] = "bin/CARD_Genre.bin";
