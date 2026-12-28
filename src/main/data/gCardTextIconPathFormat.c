/* gCardTextIconPathFormat (24 bytes, 4-aligned): OS_SPrintf-style format string.
 * "/Duel2D/icon16_%s.LZ5bg" (23 chars + NUL).
 * Reader(s): CardText_LoadIconPicture (relocs.txt from:0x0202d3bc kind:load
 * to:0x020c6cf8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6cf8-0x020c6d10.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardTextIconPathFormat[24] = "/Duel2D/icon16_%s.LZ5bg";
