/* gCardTextIconPathFormat (24 bytes, 4-aligned): OS_SPrintf-style format string.
 * "/Duel2D/icon16_%s.LZ5bg" (23 chars + NUL). Reader(s): No outgoing relocs in this span (plain text,
 * not pointers) -- relocs.txt cross-checked over 0x020c6c18-0x020c6c30. Not const: ground truth
 * section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gCardTextIconPathFormat[24] = "/Duel2D/icon16_%s.LZ5bg";
