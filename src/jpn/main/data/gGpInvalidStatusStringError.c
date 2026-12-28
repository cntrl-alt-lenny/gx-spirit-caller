/* gGpInvalidStatusStringError (24 bytes, 4-aligned): string constant. "Invalid statusString." (21
 * chars + NUL, zero-padded to 24 bytes (automatic from array size > literal length)). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020ffb98-0x020ffbb0. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpInvalidStatusStringError[24] = "Invalid statusString.";
