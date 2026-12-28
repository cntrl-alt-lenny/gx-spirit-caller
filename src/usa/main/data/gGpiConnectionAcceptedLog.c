/* gGpiConnectionAcceptedLog (24 bytes, 4-aligned): string constant. "Connection accepted\n" (20 chars
 * + NUL, zero-padded to 24 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02101204-0x0210121c. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectionAcceptedLog[24] = "Connection accepted\n";
