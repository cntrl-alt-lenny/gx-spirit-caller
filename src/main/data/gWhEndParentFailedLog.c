/* gWhEndParentFailedLog (28 bytes, 4-aligned): string constant.
 * "WH_StateInEndParent failed\n" (27 chars + NUL).
 * Reader(s): Wh_OnParentPacketsEnded (relocs.txt from:0x0201f7a0 kind:load
 * to:0x020c6598).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6598-0x020c65b4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhEndParentFailedLog[28] = "WH_StateInEndParent failed\n";
