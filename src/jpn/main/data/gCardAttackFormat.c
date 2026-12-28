/* gCardAttackFormat (8 bytes, 4-aligned): OS_SPrintf-style format string. "ATK/%4d" (7 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020c6c70-0x020c6c78. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardAttackFormat[8] = "ATK/%4d";
