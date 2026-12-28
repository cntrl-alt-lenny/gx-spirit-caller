/* gGpiNickCountAssertText (32 bytes, 4-aligned): string constant. "count == arg->numSuggestedNicks"
 * (31 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x02100fd4-0x02100ff4. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiNickCountAssertText[32] = "count == arg->numSuggestedNicks";
