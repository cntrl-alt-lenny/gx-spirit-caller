/* gLzPathMarker (4 bytes, 4-aligned): string constant.
 * ".LZ" (3 chars + NUL).
 * Reader(s): File_Load (relocs.txt from:0x02006e14 kind:load
 * to:0x020c3f44); File_FitsMemory (relocs.txt from:0x02006ee8 kind:load
 * to:0x020c3f44); File_LoadTo (relocs.txt from:0x020070d4 kind:load
 * to:0x020c3f44).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c3f44-0x020c3f48.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gLzPathMarker[4] = ".LZ";
