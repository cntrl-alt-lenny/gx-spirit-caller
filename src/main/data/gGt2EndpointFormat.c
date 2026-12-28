/* gGt2EndpointFormat (8 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%s:%d" (5 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): Gt2_FormatEndpoint (relocs.txt from:0x02065040 kind:load
 * to:0x02101588).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101588-0x02101590.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2EndpointFormat[8] = "%s:%d";
