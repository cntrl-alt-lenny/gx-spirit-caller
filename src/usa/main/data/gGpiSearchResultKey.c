/* gGpiSearchResultKey (4 bytes, 4-aligned): string constant. "bsr" (3 chars + NUL). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02100f04-0x02100f08. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchResultKey[4] = "bsr";
