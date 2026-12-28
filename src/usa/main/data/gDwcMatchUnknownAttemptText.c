/* gDwcMatchUnknownAttemptText (24 bytes, 4-aligned): string constant. "Unknown connect attempt" (23
 * chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff998-0x020ff9b0. Not const: ground truth section is .data (delinks.txt);
 * matches this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchUnknownAttemptText[24] = "Unknown connect attempt";
