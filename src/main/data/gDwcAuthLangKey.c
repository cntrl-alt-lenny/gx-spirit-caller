/* gDwcAuthLangKey (8 bytes, 4-aligned): string constant.
 * "lang" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): DwcAuth_AppendRequestFields (relocs.txt from:0x020409b8 kind:load
 * to:0x020fe6e0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe6e0-0x020fe6e8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthLangKey[8] = "lang";
