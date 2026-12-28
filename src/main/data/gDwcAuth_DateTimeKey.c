/* gDwcAuth_DateTimeKey (12 bytes, 4-aligned): string constant.
 * "datetime" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcAuth_ParseReply (relocs.txt from:0x0203fc60 kind:load
 * to:0x020fe618).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe618-0x020fe624.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuth_DateTimeKey[12] = "datetime";
