/* gGpiConnClosedAssertText (20 bytes, 4-aligned): string constant.
 * "connClosed != NULL" (18 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Gpi_FillInputBuffer (relocs.txt from:0x02057d14 kind:load
 * to:0x02100140).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100140-0x02100154.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnClosedAssertText[20] = "connClosed != NULL";
