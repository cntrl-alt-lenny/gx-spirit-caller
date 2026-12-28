/* gDwcAuthDevTimeKey (8 bytes, 4-aligned): string constant.
 * "devtime" (7 chars + NUL).
 * Reader(s): DwcAuth_AppendRequestFields (relocs.txt from:0x020409c0 kind:load
 * to:0x020fe6f0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe6f0-0x020fe6f8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthDevTimeKey[8] = "devtime";
