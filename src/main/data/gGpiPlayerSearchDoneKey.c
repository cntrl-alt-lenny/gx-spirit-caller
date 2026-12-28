/* gGpiPlayerSearchDoneKey (8 bytes, 4-aligned): string constant.
 * "psrdone" (7 chars + NUL).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205f800 kind:load
 * to:0x02101054).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101054-0x0210105c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPlayerSearchDoneKey[8] = "psrdone";
