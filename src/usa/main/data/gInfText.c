/* gInfText (4 bytes, 4-aligned): string constant. "INF" (3 chars + NUL). No outgoing relocs in this
 * span (plain text, not pointers) -- relocs.txt cross-checked over 0x02102998-0x0210299c. Not const:
 * ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gInfText[4] = "INF";
