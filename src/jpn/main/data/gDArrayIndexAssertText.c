/* gDArrayIndexAssertText (32 bytes, 4-aligned): string constant. "(n >= 0) && (n < array->count)" (30
 * chars + NUL, zero-padded to 32 bytes (automatic from array size > literal length)). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020ffa30-0x020ffa50. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDArrayIndexAssertText[32] = "(n >= 0) && (n < array->count)";
