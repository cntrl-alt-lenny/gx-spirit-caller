/* gDwcMatchServerFullReason (12 bytes, 4-aligned): string constant. "Server full" (11 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020ff98c-0x020ff998. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchServerFullReason[12] = "Server full";
