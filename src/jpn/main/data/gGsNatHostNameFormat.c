/* gGsNatHostNameFormat (8 bytes, 4-aligned): OS_SPrintf-style format string. "%s.%s" (5 chars + NUL,
 * zero-padded to 8 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x021014f8-0x02101500. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGsNatHostNameFormat[8] = "%s.%s";
