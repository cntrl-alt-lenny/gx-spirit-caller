/* gGpiAssertCommandNotNull (16 bytes, 4-aligned): string constant. "command != NULL" (15 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x0210121c-0x0210122c. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiAssertCommandNotNull[16] = "command != NULL";
