/* gDwcAuthGameCodeHeader (16 bytes, 4-aligned): string constant.
 * "HTTP_X_GAMECD" (13 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): DwcAuth_AppendRequestFields (relocs.txt from:0x020409d4 kind:load
 * to:0x020fe72c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe72c-0x020fe73c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthGameCodeHeader[16] = "HTTP_X_GAMECD";
