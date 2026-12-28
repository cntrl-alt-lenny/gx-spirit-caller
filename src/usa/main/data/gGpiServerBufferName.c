/* gGpiServerBufferName (4 bytes, 4-aligned): string constant. "CM" (2 chars + NUL, zero-padded to 4
 * bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x020ffd74-0x020ffd78. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiServerBufferName[4] = "CM";
