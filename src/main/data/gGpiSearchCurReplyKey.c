/* gGpiSearchCurReplyKey (4 bytes, 4-aligned): string constant.
 * "cur" (3 chars + NUL).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205f810 kind:load
 * to:0x02101074).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101074-0x02101078.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchCurReplyKey[4] = "cur";
