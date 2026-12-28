/* gGpiBytesReadAssertText (20 bytes, 4-aligned): string constant.
 * "bytesRead != NULL" (17 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Gpi_FillInputBuffer (relocs.txt from:0x02057d0c kind:load
 * to:0x0210012c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210012c-0x02100140.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBytesReadAssertText[20] = "bytesRead != NULL";
