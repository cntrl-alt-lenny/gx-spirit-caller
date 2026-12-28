/* gGpiAssertResultNotNoError (24 bytes, 4-aligned): string constant. "result != GP_NO_ERROR" (21 chars
 * + NUL, zero-padded to 24 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x021001e8-0x02100200. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiAssertResultNotNoError[24] = "result != GP_NO_ERROR";
