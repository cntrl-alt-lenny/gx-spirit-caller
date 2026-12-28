/* gDwcHttpConnectionCloseValue (8 bytes, 4-aligned): string constant.
 * "close" (5 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): DwcHttp_FinishHeaders (relocs.txt from:0x02042058 kind:load
 * to:0x020fe9c8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe9c8-0x020fe9d0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcHttpConnectionCloseValue[8] = "close";
