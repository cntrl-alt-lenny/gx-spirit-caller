/* gGpInvalidLocationError (24 bytes, 4-aligned): string constant. "Invalid locationString." (23 chars
 * + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020ffbb0-0x020ffbc8. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpInvalidLocationError[24] = "Invalid locationString.";
