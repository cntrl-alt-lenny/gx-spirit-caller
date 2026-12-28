/* gDwcAuthTokenKey (8 bytes, 4-aligned): string constant.
 * "token" (5 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): DwcAuth_ParseReply (relocs.txt from:0x0203fc44 kind:load
 * to:0x020fe5fc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe5fc-0x020fe604.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthTokenKey[8] = "token";
