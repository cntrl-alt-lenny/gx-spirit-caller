/* gGt2ShortenAssertText (36 bytes, 4-aligned): string constant. "shortenBy <= (buffer->len - start)"
 * (34 chars + NUL, zero-padded to 36 bytes (automatic from array size > literal length)). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02101374-0x02101398. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2ShortenAssertText[36] = "shortenBy <= (buffer->len - start)";
