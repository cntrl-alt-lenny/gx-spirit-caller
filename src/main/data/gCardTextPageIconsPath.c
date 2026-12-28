/* gCardTextPageIconsPath (24 bytes, 4-aligned): file/archive path string.
 * "/Duel2D/page_lr.LZ5bg" (21 chars + NUL, zero-padded to 24 bytes
 * (automatic from array size > literal length)).
 * Reader(s): CardText_SetVisible (relocs.txt from:0x0202cc80 kind:load
 * to:0x020c6ca8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6ca8-0x020c6cc0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardTextPageIconsPath[24] = "/Duel2D/page_lr.LZ5bg";
