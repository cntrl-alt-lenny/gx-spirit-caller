/* gCardRubyNamesPath (20 bytes, 4-aligned): string constant.
 * "bin/CARD_Name_R.bin" (19 chars + NUL).
 * Reader(s): Card_GetRubyName (relocs.txt from:0x0202b290 kind:load
 * to:0x020c6a38).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6a38-0x020c6a4c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardRubyNamesPath[20] = "bin/CARD_Name_R.bin";
