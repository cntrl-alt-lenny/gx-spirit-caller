/* gCardUnknownDefenseText (12 bytes, 4-aligned): string constant.
 * "DEF/   ?" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): CardText_DrawData (relocs.txt from:0x0202d98c kind:load
 * to:0x020c6d58).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6d58-0x020c6d64.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardUnknownDefenseText[12] = "DEF/   ?";
