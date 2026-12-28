/* gGpiValidDateAssertText (24 bytes, 4-aligned): string constant.
 * "gpiIsValidDate(d, m, y)" (23 chars + NUL).
 * Reader(s): Gpi_UnpackDate (relocs.txt from:0x0205ba50 kind:load
 * to:0x02100a64).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100a64-0x02100a7c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiValidDateAssertText[24] = "gpiIsValidDate(d, m, y)";
