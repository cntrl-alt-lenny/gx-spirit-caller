/* gPackIndexPathFormat (20 bytes, 4-aligned): OS_SPrintf-style format string.
 * "bin/PACK_Indx%s.bin" (19 chars + NUL).
 * Reader(s): PackText_Load (relocs.txt from:0x0202c324 kind:load
 * to:0x020c6b1c); PackText_LoadNames (relocs.txt from:0x0202c3bc kind:load
 * to:0x020c6b1c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6b1c-0x020c6b30.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gPackIndexPathFormat[20] = "bin/PACK_Indx%s.bin";
