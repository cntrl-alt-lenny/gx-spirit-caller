/* gGt2BufferShortSpaceAssertText (36 bytes, 4-aligned): string constant. "(buffer->len + 2) <=
 * buffer->size" (33 chars + NUL, zero-padded to 36 bytes (automatic from array size > literal
 * length)). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x021013bc-0x021013e0. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2BufferShortSpaceAssertText[36] = "(buffer->len + 2) <= buffer->size";
