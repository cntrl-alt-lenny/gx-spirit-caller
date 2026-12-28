/* gDwcAuthLocatorKey (8 bytes, 4-aligned): string constant. "locator" (7 chars + NUL). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020fe524-0x020fe52c. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthLocatorKey[8] = "locator";
