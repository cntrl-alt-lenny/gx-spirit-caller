/* gGsServerListFileName (16 bytes, 4-aligned): string constant. "sb_serverlist.c" (15 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x02101cd0-0x02101ce0. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsServerListFileName[16] = "sb_serverlist.c";
