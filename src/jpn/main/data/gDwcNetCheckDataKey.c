/* gDwcNetCheckDataKey (8 bytes, 4-aligned): string constant. "data" (4 chars + NUL, zero-padded to 8
 * bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x020fea6c-0x020fea74. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckDataKey[8] = "data";
