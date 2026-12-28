/* gGsBrowserKeyFormat (4 bytes, 4-aligned): OS_SPrintf-style format string. "\\%s" (3 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x02101ca0-0x02101ca4. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsBrowserKeyFormat[4] = "\\%s";
