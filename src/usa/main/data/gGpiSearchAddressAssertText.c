/* gGpiSearchAddressAssertText (32 bytes, 4-aligned): string constant. "address.sin_addr.s_addr != 0"
 * (28 chars + NUL, zero-padded to 32 bytes (automatic from array size > literal length)). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02101094-0x021010b4. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchAddressAssertText[32] = "address.sin_addr.s_addr != 0";
