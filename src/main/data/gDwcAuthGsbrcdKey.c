/* gDwcAuthGsbrcdKey (8 bytes, 4-aligned): string constant.
 * "gsbrcd" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcAuth_BuildRequestFields (relocs.txt from:0x0203f950 kind:load
 * to:0x020fe5bc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe5bc-0x020fe5c4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthGsbrcdKey[8] = "gsbrcd";
