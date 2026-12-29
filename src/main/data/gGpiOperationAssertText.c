/* gGpiOperationAssertText (20 bytes, 4-aligned): string constant.
 * "operation != NULL" (17 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Gpi_QueueOperationResult (relocs.txt from:0x0205c248 kind:load
 * to:0x02100b40).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100b40-0x02100b54.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiOperationAssertText[20] = "operation != NULL";
