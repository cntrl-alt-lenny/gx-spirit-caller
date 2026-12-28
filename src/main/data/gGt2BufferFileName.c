/* gGt2BufferFileName (12 bytes, 4-aligned): string constant.
 * "gt2Buffer.c" (11 chars + NUL).
 * Reader(s): Gt2_RemoveBufferRange (relocs.txt from:0x020613d0 kind:load
 * to:0x02101448); Gt2_AppendBytes (relocs.txt from:0x02061460 kind:load
 * to:0x02101448); Gt2_AppendBigEndian16 (relocs.txt from:0x020614d4 kind:load
 * to:0x02101448); +1 more reader(s), same relocs.txt to:0x02101448.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101448-0x02101454.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2BufferFileName[12] = "gt2Buffer.c";
