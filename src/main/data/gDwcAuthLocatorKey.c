/* gDwcAuthLocatorKey (8 bytes, 4-aligned): string constant.
 * "locator" (7 chars + NUL).
 * Reader(s): DwcAuth_ParseReply (relocs.txt from:0x0203fc50 kind:load
 * to:0x020fe604).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe604-0x020fe60c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthLocatorKey[8] = "locator";
