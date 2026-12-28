/* gDwcMatchFilterJoinText (8 bytes, 4-aligned): string constant.
 * " and ()" (7 chars + NUL).
 * Reader(s): DwcMatch_StartOpponentSearch (relocs.txt from:0x02051608 kind:load
 * to:0x020ffa90).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffa90-0x020ffa98.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchFilterJoinText[8] = " and ()";
