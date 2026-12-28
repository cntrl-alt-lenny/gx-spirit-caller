/* gDArrayInsertIndexAssertText (32 bytes, 4-aligned): string constant. "(n >= 0) && (n <=
 * array->count)" (31 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x020ffa5c-0x020ffa7c. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gDArrayInsertIndexAssertText[32] = "(n >= 0) && (n <= array->count)";
