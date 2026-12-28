/* gGt2BufferStartAssertText (24 bytes, 4-aligned): string constant.
 * "start <= buffer->len" (20 chars + NUL, zero-padded to 24 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Gt2_RemoveBufferRange (relocs.txt from:0x020613cc kind:load
 * to:0x02101430).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101430-0x02101448.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2BufferStartAssertText[24] = "start <= buffer->len";
