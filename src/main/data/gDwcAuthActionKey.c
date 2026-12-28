/* gDwcAuthActionKey (8 bytes, 4-aligned): string constant.
 * "action" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcAuth_BuildRequestFields (relocs.txt from:0x0203f948 kind:load
 * to:0x020fe5ac).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe5ac-0x020fe5b4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthActionKey[8] = "action";
