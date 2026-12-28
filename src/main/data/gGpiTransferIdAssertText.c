/* gGpiTransferIdAssertText (12 bytes, 4-aligned): string constant.
 * "transferID" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_SendTransferHeader (relocs.txt from:0x0205c3b0 kind:load
 * to:0x02100b84).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100b84-0x02100b90.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiTransferIdAssertText[12] = "transferID";
