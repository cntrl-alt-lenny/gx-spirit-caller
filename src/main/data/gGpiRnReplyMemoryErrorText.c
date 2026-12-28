/* gGpiRnReplyMemoryErrorText (16 bytes, 4-aligned): string constant.
 * "Out of memory." (14 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_HandleRnReply (relocs.txt from:0x0205ffbc kind:load
 * to:0x02101224).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101224-0x02101234.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiRnReplyMemoryErrorText[16] = "Out of memory.";
