/* gDwcAuthIngameNameKey (12 bytes, 4-aligned): string constant.
 * "ingamesn" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcAuth_BuildRequestFields (relocs.txt from:0x0203f964 kind:load
 * to:0x020fe5d0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe5d0-0x020fe5dc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthIngameNameKey[12] = "ingamesn";
