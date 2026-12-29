/* gGpiSearchNewUserReplyKey (4 bytes, 4-aligned): string constant.
 * "nur" (3 chars + NUL).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205f818 kind:load
 * to:0x02101080).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101080-0x02101084.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchNewUserReplyKey[4] = "nur";
