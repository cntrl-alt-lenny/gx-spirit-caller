/* gDefaultDeckPath (20 bytes, 4-aligned): string constant.
 * "deck/default.ydc" (16 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Save_SetStarterDeck (relocs.txt from:0x02013974 kind:load
 * to:0x020c59c4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c59c4-0x020c59d8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDefaultDeckPath[20] = "deck/default.ydc";
