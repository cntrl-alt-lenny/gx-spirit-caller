/* gGt2BufferLengthAssertText (28 bytes, 4-aligned): string constant. "buffer->len < buffer->size" (26
 * chars + NUL, zero-padded to 28 bytes (automatic from array size > literal length)). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x021013e0-0x021013fc. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2BufferLengthAssertText[28] = "buffer->len < buffer->size";
