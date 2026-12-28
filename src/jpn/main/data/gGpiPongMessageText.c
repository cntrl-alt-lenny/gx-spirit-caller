/* gGpiPongMessageText (4 bytes, 4-aligned): string constant. "1" (1 chars + NUL, zero-padded to 4
 * bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x020fff9c-0x020fffa0. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiPongMessageText[4] = "1";
