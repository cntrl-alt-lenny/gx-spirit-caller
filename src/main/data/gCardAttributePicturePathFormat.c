/* gCardAttributePicturePathFormat (24 bytes, 4-aligned): OS_SPrintf-style format string.
 * "/Duel2D/attr16_%s.LZ5bg" (23 chars + NUL).
 * Reader(s): CardText_LoadAttributePicture (relocs.txt from:0x0202d4a0 kind:load
 * to:0x020c6d10).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6d10-0x020c6d28.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardAttributePicturePathFormat[24] = "/Duel2D/attr16_%s.LZ5bg";
