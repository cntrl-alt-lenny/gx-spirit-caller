/* gGpiInvalidDateErrorText (16 bytes, 4-aligned): string constant.
 * "Invalid date." (13 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_UnpackDate (relocs.txt from:0x0205ba58 kind:load
 * to:0x02100a7c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100a7c-0x02100a8c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiInvalidDateErrorText[16] = "Invalid date.";
