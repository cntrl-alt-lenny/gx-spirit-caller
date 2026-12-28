/* gGpiProfileIdAssertText (8 bytes, 4-aligned): string constant. "id > 0" (6 chars + NUL, zero-padded
 * to 8 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x02100c94-0x02100c9c. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiProfileIdAssertText[8] = "id > 0";
