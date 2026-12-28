/* gGpiInvalidInfoError (16 bytes, 4-aligned): string constant.
 * "Invalid info." (13 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a970 kind:load
 * to:0x021007c8); Gpi_SetProfileNumericField (relocs.txt from:0x0205ae48 kind:load
 * to:0x021007c8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021007c8-0x021007d8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiInvalidInfoError[16] = "Invalid info.";
