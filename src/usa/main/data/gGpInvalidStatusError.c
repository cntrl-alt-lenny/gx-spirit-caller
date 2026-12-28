/* gGpInvalidStatusError (16 bytes, 4-aligned): string constant. "Invalid status." (15 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020ffbf0-0x020ffc00. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpInvalidStatusError[16] = "Invalid status.";
