/* gDwcMatchUnknownAttemptText (24 bytes, 4-aligned): string constant.
 * "Unknown connect attempt" (23 chars + NUL).
 * Reader(s): DwcMatch_HandleIncomingConnection (relocs.txt from:0x020506a4 kind:load
 * to:0x020ffa78).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffa78-0x020ffa90.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchUnknownAttemptText[24] = "Unknown connect attempt";
