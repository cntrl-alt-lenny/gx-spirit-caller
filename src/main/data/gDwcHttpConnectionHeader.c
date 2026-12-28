/* gDwcHttpConnectionHeader (12 bytes, 4-aligned): string constant.
 * "Connection" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): DwcHttp_FinishHeaders (relocs.txt from:0x02042054 kind:load
 * to:0x020fe9bc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe9bc-0x020fe9c8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcHttpConnectionHeader[12] = "Connection";
