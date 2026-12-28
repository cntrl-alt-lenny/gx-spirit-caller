/* gGpiConnectionRejectedText (24 bytes, 4-aligned): string constant.
 * "Connection rejected\n" (20 chars + NUL, zero-padded to 24 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Gpi_PollConnection (relocs.txt from:0x020602bc kind:load
 * to:0x021012cc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021012cc-0x021012e4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectionRejectedText[24] = "Connection rejected\n";
