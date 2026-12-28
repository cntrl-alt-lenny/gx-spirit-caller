/* gGpiFileName (8 bytes, 4-aligned): string constant.
 * "gpi.c" (5 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): Gpi_ProcessConnection (relocs.txt from:0x02056254 kind:load
 * to:0x020ffe48).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffe48-0x020ffe50.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiFileName[8] = "gpi.c";
