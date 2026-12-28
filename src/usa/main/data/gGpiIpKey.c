/* gGpiIpKey (8 bytes, 4-aligned): string constant. "|ip|" (4 chars + NUL, zero-padded to 8 bytes
 * (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span (plain
 * text, not pointers) -- relocs.txt cross-checked over 0x020fff8c-0x020fff94. Not const: ground truth
 * section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiIpKey[8] = "|ip|";
