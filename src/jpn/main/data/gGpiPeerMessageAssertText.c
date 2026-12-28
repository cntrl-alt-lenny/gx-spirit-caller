/* gGpiPeerMessageAssertText (16 bytes, 4-aligned): string constant. "message != NULL" (15 chars +
 * NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x02100ac4-0x02100ad4. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerMessageAssertText[16] = "message != NULL";
