/* gGpi_SexMaleValue (4 bytes, 4-aligned): string constant.
 * "0" (1 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a91c kind:load
 * to:0x02100878); Gpi_SetProfileNumericField (relocs.txt from:0x0205adf8 kind:load
 * to:0x02100878).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100878-0x0210087c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpi_SexMaleValue[4] = "0";
