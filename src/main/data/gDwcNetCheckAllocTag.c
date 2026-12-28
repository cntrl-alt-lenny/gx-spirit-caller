/* gDwcNetCheckAllocTag (20 bytes, 4-aligned): string constant.
 * "ALLOC DWCnetcheck" (17 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): DwcNetCheck_StartCheck (relocs.txt from:0x020434c0 kind:load
 * to:0x020feba4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feba4-0x020febb8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckAllocTag[20] = "ALLOC DWCnetcheck";
