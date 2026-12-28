/* gGsServerListStateAssertText (32 bytes, 4-aligned): string constant. "slist->state ==
 * sl_disconnected" (31 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x02101cf8-0x02101d18. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGsServerListStateAssertText[32] = "slist->state == sl_disconnected";
