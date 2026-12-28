/* gGt2BufferLengthAssertText (28 bytes, 4-aligned): string constant.
 * "buffer->len < buffer->size" (26 chars + NUL, zero-padded to 28 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Gt2_AppendByte (relocs.txt from:0x02061528 kind:load
 * to:0x021014c0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021014c0-0x021014dc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2BufferLengthAssertText[28] = "buffer->len < buffer->size";
