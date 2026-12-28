/* gDwcAuthFreeWorkTag (16 bytes, 4-aligned): string constant.
 * "FREE DWCauth" (12 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): DwcAuth_FreeResources (relocs.txt from:0x020403d0 kind:load
 * to:0x020fe66c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe66c-0x020fe67c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthFreeWorkTag[16] = "FREE DWCauth";
