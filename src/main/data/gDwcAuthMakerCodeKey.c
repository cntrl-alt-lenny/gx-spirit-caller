/* gDwcAuthMakerCodeKey (8 bytes, 4-aligned): string constant.
 * "makercd" (7 chars + NUL).
 * Reader(s): DwcAuth_AppendRequestFields (relocs.txt from:0x020409ac kind:load
 * to:0x020fe6c8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe6c8-0x020fe6d0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthMakerCodeKey[8] = "makercd";
