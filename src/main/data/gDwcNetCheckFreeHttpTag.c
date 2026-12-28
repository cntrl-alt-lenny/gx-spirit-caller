/* gDwcNetCheckFreeHttpTag (16 bytes, 4-aligned): string constant.
 * "FREE DWChttp" (12 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): DwcNetCheck_FreeResources (relocs.txt from:0x020433c0 kind:load
 * to:0x020feb80).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feb80-0x020feb90.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckFreeHttpTag[16] = "FREE DWChttp";
