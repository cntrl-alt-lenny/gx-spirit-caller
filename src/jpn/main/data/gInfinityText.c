/* gInfinityText (4 bytes, 4-aligned): string constant. "inf" (3 chars + NUL). No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x0210299c-0x021029a0. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gInfinityText[4] = "inf";
