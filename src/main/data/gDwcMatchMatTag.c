/* gDwcMatchMatTag (4 bytes, 4-aligned): string constant.
 * "MAT" (3 chars + NUL).
 * Reader(s): DwcMatch_SendBuddyCommand (relocs.txt from:0x0204e9ac kind:load
 * to:0x020ff9e4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff9e4-0x020ff9e8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchMatTag[4] = "MAT";
