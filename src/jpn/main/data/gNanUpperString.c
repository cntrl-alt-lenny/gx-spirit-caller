/* gNanUpperString (4 bytes, 4-aligned): string constant. "NAN" (3 chars + NUL). No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x021029b0-0x021029b4. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gNanUpperString[4] = "NAN";
