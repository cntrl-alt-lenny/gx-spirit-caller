/* gGpiInvalidZipCodeError (20 bytes, 4-aligned): string constant. "Invalid zipcode." (16 chars + NUL,
 * zero-padded to 20 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x0210082c-0x02100840. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiInvalidZipCodeError[20] = "Invalid zipcode.";
