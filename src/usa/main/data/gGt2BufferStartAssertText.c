/* gGt2BufferStartAssertText (24 bytes, 4-aligned): string constant. "start <= buffer->len" (20 chars +
 * NUL, zero-padded to 24 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02101350-0x02101368. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2BufferStartAssertText[24] = "start <= buffer->len";
