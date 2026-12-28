/* gGpiConnectedAssertText (24 bytes, 4-aligned): string constant.
 * "state == GPI_CONNECTED" (22 chars + NUL, zero-padded to 24 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Gpi_PollServerConnect (relocs.txt from:0x020589fc kind:load
 * to:0x02100398).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100398-0x021003b0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectedAssertText[24] = "state == GPI_CONNECTED";
