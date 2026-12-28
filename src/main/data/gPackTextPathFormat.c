/* gPackTextPathFormat (20 bytes, 4-aligned): OS_SPrintf-style format string.
 * "bin/PACK_Desc%s.bin" (19 chars + NUL).
 * Reader(s): PackText_Load (relocs.txt from:0x0202c330 kind:load
 * to:0x020c6b44).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6b44-0x020c6b58.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gPackTextPathFormat[20] = "bin/PACK_Desc%s.bin";
